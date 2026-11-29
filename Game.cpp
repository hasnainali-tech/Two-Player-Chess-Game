#include "Game.h"

Game::Game()
    : board(), whitePlayer("White Player", true),
      blackPlayer("Black Player", false), currentPlayer(&whitePlayer),
      history(), undoStack(), scoreTree(), positionTable(),
      halfmoveClock(0), fullmoveNumber(1),
      gameOver(false), gameResult(""), lastMessage("") {
}

void Game::notify(string message) {
    lastMessage = message;
}

void Game::resetGame() {
    board.initializeBoard();
    history.cleanHistory();
    undoStack.clear();
    positionTable.clear();

    halfmoveClock = 0;
    fullmoveNumber = 1;
    gameOver = false;
    gameResult = "";
    lastMessage = "";
    currentPlayer = &whitePlayer;

    recordPosition();
}

bool Game::tryMove(int startRow, int startCol, int endRow, int endCol,
                   char promotionChar) {
    lastMessage = "";

    if (gameOver) {
        notify("The game is over. Restart to play again.");
        return false;
    }

    Piece* piece = board.getPiece(startRow, startCol);
    if (piece == nullptr) {
        notify("There is no piece on " + squareName(startRow, startCol) + ".");
        return false;
    }

    if (piece->getColor() != currentPlayer->getColor()) {
        if (piece->getColor()) {
            notify("That piece belongs to White. It is " +
                   currentPlayer->getName() + "'s turn (" +
                   currentPlayer->getColorName() + ").");
        } else {
            notify("That piece belongs to Black. It is " +
                   currentPlayer->getName() + "'s turn (" +
                   currentPlayer->getColorName() + ").");
        }
        return false;
    }

    if (startRow == endRow && startCol == endCol) {
        notify("A piece must move to a different square.");
        return false;
    }

    Piece* destination = board.getPiece(endRow, endCol);
    if (destination != nullptr &&
        destination->getColor() == piece->getColor()) {
        notify("You cannot capture your own piece.");
        return false;
    }

    if (!piece->isValidMove(startRow, startCol, endRow, endCol, board)) {
        notify(describeInvalidMove(piece, startRow, startCol,
                                   endRow, endCol));
        return false;
    }

    bool promotionNeeded = piece->getType() == PAWN &&
                           (endRow == 0 || endRow == 7);
    if (!promotionNeeded && promotionChar != '\0') {
        notify("Promotion is only allowed when a pawn reaches the last rank.");
        return false;
    }

    Move move(startRow, startCol, endRow, endCol);
    if (!move.prepare(board)) {
        notify("That move could not be prepared.");
        return false;
    }

    // Check king safety before asking for a promotion piece. This keeps the
    // GUI from showing a chooser for a move that is illegal anyway.
    if (wouldLeaveKingInCheck(board, move, currentPlayer->getColor())) {
        if (isInCheck(board, currentPlayer->getColor())) {
            notify("Your king is in check. You must make a move "
                   "that removes the check.");
        } else {
            notify("That move would leave your king in check.");
        }
        return false;
    }

    if (promotionNeeded) {
        if (promotionChar == '\0') {
            notify("Pawn promotion requires choosing Q, R, B, or N.");
            return false;
        }
        PieceType promotionType = promotionFromChar(promotionChar);
        if (promotionType == NONE) {
            notify("Invalid promotion. Choose Q, R, B, or N.");
            return false;
        }
        move.promotionType = promotionType;
    }

    move.previousHalfmoveClock = halfmoveClock;
    char movingSymbol = piece->getSymbol();
    bool moverWasWhite = currentPlayer->getColor();

    if (!move.execute(board)) {
        notify("The move could not be executed.");
        return false;
    }

    bool pawnMove = move.movingType == PAWN;
    if (pawnMove || move.isCapture) {
        halfmoveClock = 0;
    } else {
        halfmoveClock++;
    }

    if (moverWasWhite) {
        currentPlayer = &blackPlayer;
    } else {
        currentPlayer = &whitePlayer;
        fullmoveNumber++;
    }

    recordPosition();

    bool sideToMove = currentPlayer->getColor();
    bool inCheck = isInCheck(board, sideToMove);
    bool anyLegal = hasAnyLegalMove(board, sideToMove);
    bool checkmate = inCheck && !anyLegal;
    bool stalemate = !inCheck && !anyLegal;

    int repetition = positionTable.getCount(board.positionKey(sideToMove));
    bool threefold = repetition >= 3;
    bool fiftyMove = isFiftyMoveDraw(halfmoveClock);
    bool insufficient = isInsufficientMaterial(board);

    string notation = buildNotation(move, inCheck && !checkmate, checkmate);
    history.addMove(move.startRow, move.startCol, move.endRow, move.endCol,
                    movingSymbol, moverWasWhite, notation);
    move.notation = notation;
    undoStack.push(move);

    if (checkmate) {
        endGame(moverWasWhite, false, "Checkmate.");
    } else if (stalemate) {
        endGame(false, true, "Stalemate.");
    } else if (threefold) {
        endGame(false, true, "Draw by threefold repetition.");
    } else if (fiftyMove) {
        endGame(false, true, "Draw by the fifty-move rule.");
    } else if (insufficient) {
        endGame(false, true, "Draw by insufficient material.");
    }

    return true;
}

string Game::buildNotation(Move move, bool check, bool checkmate) const {
    string result = "";

    if (move.isCastling) {
        if (move.isKingsideCastle) {
            result = "O-O";
        } else {
            result = "O-O-O";
        }
    } else {
        string from = squareName(move.startRow, move.startCol);
        string to = squareName(move.endRow, move.endCol);
        if (move.movingType == PAWN) {
            result = from;
            if (move.isCapture) {
                result += "x";
            } else {
                result += "-";
            }
            result += to;
        } else {
            result = pieceTypeLetter(move.movingType) + from;
            if (move.isCapture) {
                result += "x";
            } else {
                result += "-";
            }
            result += to;
        }

        if (move.isPromotion()) {
            result += '=';
            result += pieceTypeLetter(move.promotionType);
        }
        if (move.isEnPassant) {
            result += " e.p.";
        }
    }

    if (checkmate) {
        result += '#';
    } else if (check) {
        result += '+';
    }
    return result;
}

string Game::describeInvalidMove(Piece* piece, int startRow, int startCol,
                                 int endRow, int endCol) const {
    Piece* destination = board.getPiece(endRow, endCol);
    if (destination != nullptr &&
        destination->getColor() == piece->getColor()) {
        return "You cannot capture your own piece.";
    }

    string message = "";
    PieceType type = piece->getType();
    int rowDiff = endRow - startRow;
    if (rowDiff < 0) {
        rowDiff = -rowDiff;
    }
    int colDiff = endCol - startCol;
    if (colDiff < 0) {
        colDiff = -colDiff;
    }

    if ((type == ROOK || type == BISHOP || type == QUEEN) &&
        !board.isPathClear(startRow, startCol, endRow, endCol)) {
        message = "The path is blocked by another piece.";
    } else if (type == KNIGHT) {
        message = "Knights move in an L-shape (two squares one way, "
                  "one square perpendicular).";
    } else if (type == BISHOP) {
        message = "Bishops move diagonally and cannot jump over pieces.";
    } else if (type == ROOK) {
        message = "Rooks move horizontally or vertically and cannot "
                  "jump over pieces.";
    } else if (type == QUEEN) {
        message = "Queens move horizontally, vertically, or diagonally.";
    } else if (type == KING) {
        if (colDiff == 2) {
            message = "Castling is not available: the king or rook has "
                      "moved, the path is blocked, or the king is in "
                      "check / crossing an attacked square.";
        } else {
            message = "The king moves one square in any direction and "
                      "may not move into check.";
        }
    } else if (type == PAWN) {
        int direction = piece->getColor() ? -1 : 1;
        int forward = endRow - startRow;
        int startRank = piece->getColor() ? 6 : 1;
        if (forward * direction < 0) {
            message = "Pawns cannot move backward.";
        } else if (rowDiff == 2 && startRow != startRank) {
            message = "A pawn may move two squares only from its "
                      "starting rank.";
        } else if (colDiff == 1 && board.isEmpty(endRow, endCol)) {
            message = "Pawns capture diagonally; the destination is "
                      "empty (en passant is available only immediately "
                      "after an enemy double-step).";
        } else if (endCol == startCol && !board.isEmpty(endRow, endCol)) {
            message = "The square in front of the pawn is occupied.";
        } else {
            message = "That is not a legal pawn move.";
        }
    } else {
        message = "That move does not follow the movement rules for "
                  "that piece.";
    }

    if (isInCheck(board, piece->getColor())) {
        message += " Your king is in check; the move must remove the check.";
    }
    return message;
}

char Game::pieceTypeLetter(PieceType type) const {
    if (type == KING) {
        return 'K';
    }
    if (type == QUEEN) {
        return 'Q';
    }
    if (type == ROOK) {
        return 'R';
    }
    if (type == BISHOP) {
        return 'B';
    }
    if (type == KNIGHT) {
        return 'N';
    }
    if (type == PAWN) {
        return 'P';
    }
    return '?';
}

PieceType Game::promotionFromChar(char c) const {
    if (c >= 'a' && c <= 'z') {
        c = c - 32;   // Convert to uppercase without <cctype>.
    }
    if (c == 'Q') {
        return QUEEN;
    }
    if (c == 'R') {
        return ROOK;
    }
    if (c == 'B') {
        return BISHOP;
    }
    if (c == 'N') {
        return KNIGHT;
    }
    return NONE;
}

string Game::squareName(int row, int col) const {
    string name = "";
    name += (char)('a' + col);
    name += (char)('8' - row);
    return name;
}

void Game::undoLastMove() {
    if (gameOver) {
        notify("The game has ended; undo is disabled.");
        return;
    }
    if (undoStack.isEmpty()) {
        notify("There are no moves to undo.");
        return;
    }

    Move undone;
    if (!undoStack.pop(undone)) {
        notify("Could not undo the move.");
        return;
    }

    // The current position (after the move) is being removed from history.
    positionTable.remove(board.positionKey(currentPlayer->getColor()));

    if (!undone.undo(board)) {
        notify("Could not restore the previous board state.");
        return;
    }

    if (currentPlayer == &whitePlayer) {
        currentPlayer = &blackPlayer;
    } else {
        currentPlayer = &whitePlayer;
    }

    halfmoveClock = undone.previousHalfmoveClock;
    history.removeLast();
    fullmoveNumber = history.getTotalMoves() / 2 + 1;

    notify("Undid " + undone.notation + ".");
}

int Game::buildLeaderboard(LeaderboardEntry out[], int max) const {
    if (out == nullptr || max <= 0) {
        return 0;
    }

    ScoreRecord records[256];
    int recordCount = scoreTree.collect(records, 256);
    int entryCount = 0;

    for (int i = 0; i < recordCount; i++) {
        int index = -1;
        for (int j = 0; j < entryCount; j++) {
            if (out[j].name == records[i].playerName) {
                index = j;
                break;
            }
        }
        if (index == -1) {
            if (entryCount >= max) {
                continue;
            }
            index = entryCount;
            entryCount++;
            out[index] = LeaderboardEntry();
            out[index].name = records[i].playerName;
        }

        out[index].totalScore += records[i].score;
        out[index].games++;
        if (records[i].result == "Win") {
            out[index].wins++;
        } else if (records[i].result == "Draw") {
            out[index].draws++;
        } else {
            out[index].losses++;
        }
    }

    return entryCount;
}

void Game::endGame(bool whiteWins, bool draw, string reason) {
    if (gameOver) {
        return;
    }
    gameOver = true;
    gameResult = reason;

    if (draw) {
        whitePlayer.recordDraw();
        blackPlayer.recordDraw();
        scoreTree.insert(whitePlayer.getName(), 0.5,
                         blackPlayer.getName(), "Draw");
        scoreTree.insert(blackPlayer.getName(), 0.5,
                         whitePlayer.getName(), "Draw");
        lastMessage = "Draw: " + reason;
    } else {
        Player* winner = &whitePlayer;
        Player* loser = &blackPlayer;
        if (!whiteWins) {
            winner = &blackPlayer;
            loser = &whitePlayer;
        }

        winner->recordWin();
        loser->recordLoss();
        scoreTree.insert(winner->getName(), 1.0, loser->getName(), "Win");
        scoreTree.insert(loser->getName(), 0.0, winner->getName(), "Loss");
        lastMessage = winner->getName() + " (" + winner->getColorName() +
                      ") wins. " + reason;
    }
}

void Game::recordPosition() {
    positionTable.add(board.positionKey(currentPlayer->getColor()));
}

ChessBoard* Game::getBoard() {
    return &board;
}

Player Game::getWhitePlayer() const {
    return whitePlayer;
}

Player Game::getBlackPlayer() const {
    return blackPlayer;
}

Player Game::getCurrentPlayer() const {
    return *currentPlayer;
}

MoveHistory* Game::getHistory() {
    return &history;
}

bool Game::isGameOver() const {
    return gameOver;
}

string Game::getGameResult() const {
    return gameResult;
}

int Game::getFullmoveNumber() const {
    return fullmoveNumber;
}

int Game::getHalfmoveClock() const {
    return halfmoveClock;
}

int Game::getCurrentRepetitionCount() const {
    return positionTable.getCount(
        board.positionKey(currentPlayer->getColor()));
}

int Game::getScoreRecordCount() const {
    return scoreTree.size();
}

string Game::getCastlingRights() const {
    return board.castlingRights();
}

bool Game::isCurrentPlayerInCheck() const {
    return isInCheck(board, currentPlayer->getColor());
}

bool Game::isLegalMove(int startRow, int startCol,
                       int endRow, int endCol) const {
    if (gameOver) {
        return false;
    }

    Piece* piece = board.getPiece(startRow, startCol);
    if (piece == nullptr || piece->getColor() != currentPlayer->getColor()) {
        return false;
    }
    if (startRow == endRow && startCol == endCol) {
        return false;
    }

    Piece* destination = board.getPiece(endRow, endCol);
    if (destination != nullptr &&
        destination->getColor() == piece->getColor()) {
        return false;
    }

    if (!piece->isValidMove(startRow, startCol, endRow, endCol, board)) {
        return false;
    }

    Move move(startRow, startCol, endRow, endCol);
    if (!move.prepare(board)) {
        return false;
    }
    return !wouldLeaveKingInCheck(board, move, currentPlayer->getColor());
}

bool Game::canUndo() const {
    return !gameOver && !undoStack.isEmpty();
}

void Game::restartGame() {
    resetGame();
    lastMessage = "New game started. White moves first.";
}

void Game::startNewGame(string whiteName, string blackName) {
    if (whiteName == "") {
        whiteName = "White Player";
    }
    if (blackName == "") {
        blackName = "Black Player";
    }

    whitePlayer = Player(whiteName, true);
    blackPlayer = Player(blackName, false);
    currentPlayer = &whitePlayer;
    resetGame();
    lastMessage = "New game started. White moves first.";
}

string Game::getLastMessage() const {
    return lastMessage;
}

void Game::clearLastMessage() {
    lastMessage = "";
}

int Game::getScoreRecords(ScoreRecord out[], int max) const {
    return scoreTree.collect(out, max);
}

bool Game::isInCheck(const ChessBoard& board, bool white) const {
    int kingRow = board.findKingRow(white);
    int kingCol = board.findKingCol(white);
    if (kingRow < 0 || kingCol < 0) {
        return false;
    }
    return board.isSquareAttacked(kingRow, kingCol, !white);
}

bool Game::wouldLeaveKingInCheck(const ChessBoard& board,
                                 Move move, bool movingWhite) const {
    ChessBoard copy = board;
    move.execute(copy);

    int kingRow = copy.findKingRow(movingWhite);
    int kingCol = copy.findKingCol(movingWhite);
    if (kingRow < 0 || kingCol < 0) {
        return true;
    }
    return copy.isSquareAttacked(kingRow, kingCol, !movingWhite);
}

bool Game::hasAnyLegalMove(const ChessBoard& board, bool white) const {
    PieceType promotions[4] = {QUEEN, ROOK, BISHOP, KNIGHT};

    for (int startRow = 0; startRow < 8; startRow++) {
        for (int startCol = 0; startCol < 8; startCol++) {
            Piece* piece = board.getPiece(startRow, startCol);
            if (piece == nullptr || piece->getColor() != white) {
                continue;
            }

            for (int endRow = 0; endRow < 8; endRow++) {
                for (int endCol = 0; endCol < 8; endCol++) {
                    if (startRow == endRow && startCol == endCol) {
                        continue;
                    }
                    Piece* destination = board.getPiece(endRow, endCol);
                    if (destination != nullptr &&
                        destination->getColor() == white) {
                        continue;
                    }
                    if (!piece->isValidMove(startRow, startCol,
                                            endRow, endCol, board)) {
                        continue;
                    }

                    Move move(startRow, startCol, endRow, endCol);
                    if (!move.prepare(board)) {
                        continue;
                    }

                    bool promotion = piece->getType() == PAWN &&
                                     (endRow == 0 || endRow == 7);
                    if (promotion) {
                        for (int i = 0; i < 4; i++) {
                            move.promotionType = promotions[i];
                            if (!wouldLeaveKingInCheck(board, move, white)) {
                                return true;
                            }
                        }
                    } else if (!wouldLeaveKingInCheck(board, move, white)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool Game::isCheckmate(const ChessBoard& board, bool white) const {
    return isInCheck(board, white) && !hasAnyLegalMove(board, white);
}

bool Game::isStalemate(const ChessBoard& board, bool white) const {
    return !isInCheck(board, white) && !hasAnyLegalMove(board, white);
}

bool Game::isFiftyMoveDraw(int clock) const {
    return clock >= 100;
}

bool Game::isInsufficientMaterial(const ChessBoard& board) const {
    int nonKingPieces = 0;
    int whiteBishops = 0;
    int blackBishops = 0;
    int whiteBishopColor = -1;
    int blackBishopColor = -1;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Piece* piece = board.getPiece(row, col);
            if (piece == nullptr || piece->getType() == KING) {
                continue;
            }

            nonKingPieces++;
            PieceType type = piece->getType();
            if (type == PAWN || type == ROOK || type == QUEEN) {
                return false;
            }

            if (type == BISHOP) {
                int color = (row + col) % 2;
                if (piece->getColor()) {
                    whiteBishops++;
                    whiteBishopColor = color;
                } else {
                    blackBishops++;
                    blackBishopColor = color;
                }
            } else if (type != KNIGHT) {
                return false;
            }
        }
    }

    if (nonKingPieces == 0) {
        return true;   // King vs king.
    }
    if (nonKingPieces == 1) {
        return true;   // King + one bishop or knight vs king.
    }
    if (nonKingPieces == 2 && whiteBishops == 1 && blackBishops == 1) {
        // King + bishop vs king + bishop on same-coloured squares.
        return whiteBishopColor == blackBishopColor;
    }
    return false;
}
