#include "ChessGUI.h"
#include "raylib.h"
#include <string>

using namespace std;

// Window layout (1000 x 800).
const int BOARD_X = 30;
const int BOARD_Y = 80;
const int SQUARE_SIZE = 80;
const int BOARD_PIXELS = 8 * SQUARE_SIZE;

const int PANEL_X = 700;
const int PANEL_Y = 40;
const int PANEL_W = 270;
const int PANEL_H = 720;
const int CONTENT_X = PANEL_X + 20;
const int CONTENT_W = PANEL_W - 40;

const Rectangle SCORES_BUTTON = {(float)CONTENT_X, 550.0f, 72.0f, 30.0f};
const Rectangle PUZZLE_BUTTON = {(float)(CONTENT_X + 79), 550.0f, 72.0f, 30.0f};
const Rectangle KNIGHT_GRAPH_BUTTON = {(float)(CONTENT_X + 158), 550.0f,
                                       72.0f, 30.0f};
const Rectangle RESTART_BUTTON = {(float)CONTENT_X, 596.0f, (float)CONTENT_W, 38.0f};
const Rectangle UNDO_BUTTON = {(float)CONTENT_X, 642.0f, (float)CONTENT_W, 38.0f};
const Rectangle EXIT_BUTTON = {(float)CONTENT_X, 688.0f, (float)CONTENT_W, 38.0f};

const Rectangle SCORES_CLOSE_BUTTON = {430.0f, 660.0f, 140.0f, 36.0f};
const Rectangle PUZZLE_CLOSE_BUTTON = {430.0f, 670.0f, 140.0f, 36.0f};
const Rectangle KNIGHT_GRAPH_CLOSE_BUTTON = {430.0f, 670.0f, 140.0f, 36.0f};

// Miniature board used by the Knight Graph overlay.
const int KNIGHT_BOARD_X = 140;
const int KNIGHT_BOARD_Y = 180;
const int KNIGHT_SQUARE_SIZE = 42;

// Colours.
const Color BACKGROUND_TOP = {22, 24, 30, 255};
const Color BACKGROUND_BOTTOM = {30, 34, 42, 255};
const Color PANEL_BG = {34, 37, 46, 255};
const Color CARD_BG = {44, 48, 60, 255};
const Color LIGHT_SQUARE = {240, 217, 181, 255};
const Color DARK_SQUARE = {181, 136, 99, 255};
const Color BOARD_FRAME = {74, 56, 42, 255};
const Color TEXT_COLOR = {236, 239, 244, 255};
const Color MUTED_COLOR = {150, 156, 170, 255};
const Color ACCENT = {127, 166, 80, 255};
const Color DANGER = {210, 90, 90, 255};
const Color COLOR_GOLD = {230, 190, 100, 255};
const Color COLOR_ORANGE = {225, 175, 115, 255};
const Color SELECTED_OVERLAY = {246, 246, 105, 120};
const Color LAST_MOVE_OVERLAY = {246, 246, 105, 65};
const Color CHECK_OVERLAY = {220, 70, 70, 130};
const Color LEGAL_DOT = {25, 70, 25, 170};
const Color CAPTURE_RING = {200, 60, 60, 220};
const Color DIM = {0, 0, 0, 150};

ChessGUI::ChessGUI(Game& game)
    : game(game), selectedRow(-1), selectedCol(-1),
      lastMoveFromRow(-1), lastMoveFromCol(-1),
      lastMoveToRow(-1), lastMoveToCol(-1),
      promotionActive(false), promotionFromRow(-1), promotionFromCol(-1),
      promotionToRow(-1), promotionToCol(-1),
      scoresOpen(false), scoresAlgorithm(INSERTION_SORT),
      leaderboardCount(0), scoreRecordCount(0),
      puzzleOpen(false), puzzleSize(8),
      knightGraphOpen(false), knightStartRow(4), knightStartCol(3),
      exitRequested(false) {
    for (int i = 0; i < 12; i++) {
        pieceTextures[i].id = 0;
    }
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            legalMoves[row][col] = false;
        }
    }

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1000, 800, "Two Player Chess");
    SetTargetFPS(60);
    loadTextures();
}

ChessGUI::~ChessGUI() {
    unloadTextures();
    CloseWindow();
}

void ChessGUI::loadTextures() {
    const char* names[12] = {
        "wK.png", "wQ.png", "wR.png", "wB.png", "wN.png", "wP.png",
        "bK.png", "bQ.png", "bR.png", "bB.png", "bN.png", "bP.png"
    };

    const char* directory = GetApplicationDirectory();
    string appDirectory = "";
    if (directory != nullptr) {
        appDirectory = directory;
    }
    if (appDirectory.length() > 0) {
        char last = appDirectory[appDirectory.length() - 1];
        if (last != '/' && last != '\\') {
            appDirectory += '/';
        }
    }

    for (int i = 0; i < 12; i++) {
        string candidates[4];
        candidates[0] = appDirectory + "assets/pieces/" + names[i];
        candidates[1] = appDirectory + "../assets/pieces/" + names[i];
        candidates[2] = string("assets/pieces/") + names[i];
        candidates[3] = string("../assets/pieces/") + names[i];

        string chosen = "";
        for (int j = 0; j < 4; j++) {
            if (FileExists(candidates[j].c_str())) {
                chosen = candidates[j];
                break;
            }
        }

        if (chosen != "") {
            pieceTextures[i] = LoadTexture(chosen.c_str());
        }
    }
}

void ChessGUI::unloadTextures() {
    for (int i = 0; i < 12; i++) {
        if (pieceTextures[i].id != 0) {
            UnloadTexture(pieceTextures[i]);
            pieceTextures[i].id = 0;
        }
    }
}

const Texture2D* ChessGUI::textureForPiece(char symbol) const {
    bool white = symbol >= 'A' && symbol <= 'Z';
    char upper = symbol;
    if (upper >= 'a' && upper <= 'z') {
        upper = upper - 32;
    }

    int index = -1;
    if (upper == 'K') {
        index = 0;
    } else if (upper == 'Q') {
        index = 1;
    } else if (upper == 'R') {
        index = 2;
    } else if (upper == 'B') {
        index = 3;
    } else if (upper == 'N') {
        index = 4;
    } else if (upper == 'P') {
        index = 5;
    } else {
        return nullptr;
    }

    if (!white) {
        index += 6;
    }
    return &pieceTextures[index];
}

void ChessGUI::drawPieceTexture(char symbol, Rectangle destination) const {
    const Texture2D* texture = textureForPiece(symbol);
    if (texture != nullptr && texture->id != 0) {
        Rectangle source;
        source.x = 0.0f;
        source.y = 0.0f;
        source.width = (float)texture->width;
        source.height = (float)texture->height;

        Vector2 origin;
        origin.x = 0.0f;
        origin.y = 0.0f;

        DrawTexturePro(*texture, source, destination, origin, 0.0f, WHITE);
        return;
    }

    // Fallback if an image is missing: draw the piece letter instead.
    char upper = symbol;
    if (upper >= 'a' && upper <= 'z') {
        upper = upper - 32;
    }
    char letter[2] = {upper, '\0'};
    int fontSize = (int)(destination.height * 0.6f);
    if (fontSize < 10) {
        fontSize = 10;
    }
    int width = MeasureText(letter, fontSize);
    int x = (int)(destination.x + (destination.width - width) / 2.0f);
    int y = (int)(destination.y + (destination.height - fontSize) / 2.0f);
    Color color = WHITE;
    if (!(symbol >= 'A' && symbol <= 'Z')) {
        color = DARKGRAY;
    }
    DrawText(letter, x, y, fontSize, color);
}

void ChessGUI::drawPiece(char symbol, int row, int col) const {
    Rectangle rect = squareRectangle(row, col);
    float padding = 4.0f;
    Rectangle destination;
    destination.x = rect.x + padding;
    destination.y = rect.y + padding;
    destination.width = rect.width - 2 * padding;
    destination.height = rect.height - 2 * padding;
    drawPieceTexture(symbol, destination);
}

void ChessGUI::run() {
    while (!exitRequested && !WindowShouldClose()) {
        updateInput();
        draw();
    }
}

void ChessGUI::updateInput() {
    Vector2 mouse = GetMousePosition();
    bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    // A promotion chooser blocks the rest of the interface.
    if (promotionActive) {
        if (IsKeyPressed(KEY_ESCAPE) ||
            IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            promotionActive = false;
            uiMessage = "Promotion cancelled.";
            return;
        }
        if (clicked) {
            char choices[4] = {'Q', 'R', 'B', 'N'};
            for (int i = 0; i < 4; i++) {
                if (CheckCollisionPointRec(mouse, promotionButtonRect(i))) {
                    applyPromotion(choices[i]);
                    return;
                }
            }
        }
        return;
    }

    if (scoresOpen) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            scoresOpen = false;
            return;
        }
        if (clicked) {
            if (CheckCollisionPointRec(mouse, SCORES_CLOSE_BUTTON)) {
                scoresOpen = false;
                return;
            }
            SortAlgorithm algorithms[3] = {
                BUBBLE_SORT, INSERTION_SORT, SELECTION_SORT
            };
            for (int i = 0; i < 3; i++) {
                if (CheckCollisionPointRec(mouse, scoreSortButton(i))) {
                    applyScoreSort(algorithms[i]);
                    return;
                }
            }
        }
        return;
    }

    if (puzzleOpen) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            puzzleOpen = false;
            return;
        }
        if (clicked) {
            if (CheckCollisionPointRec(mouse, PUZZLE_CLOSE_BUTTON)) {
                puzzleOpen = false;
                return;
            }
            for (int i = 0; i < 5; i++) {
                if (CheckCollisionPointRec(mouse, puzzleSizeButton(i))) {
                    puzzleSize = 4 + i;
                    puzzleSolution = puzzle.solvePuzzle(puzzleSize);
                    return;
                }
            }
        }
        return;
    }

    if (knightGraphOpen) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            knightGraphOpen = false;
            return;
        }
        if (clicked) {
            if (CheckCollisionPointRec(mouse, KNIGHT_GRAPH_CLOSE_BUTTON)) {
                knightGraphOpen = false;
                return;
            }
            int row = 0;
            int col = 0;
            if (knightGraphSquareAt(mouse, row, col)) {
                runKnightBfs(row, col);
                return;
            }
        }
        return;
    }

    if (clicked && CheckCollisionPointRec(mouse, RESTART_BUTTON)) {
        restartGame();
        return;
    }
    if (clicked && CheckCollisionPointRec(mouse, UNDO_BUTTON)) {
        undoMove();
        return;
    }
    if (clicked && CheckCollisionPointRec(mouse, EXIT_BUTTON)) {
        exitRequested = true;
        return;
    }
    if (clicked && CheckCollisionPointRec(mouse, SCORES_BUTTON)) {
        openScores();
        return;
    }
    if (clicked && CheckCollisionPointRec(mouse, PUZZLE_BUTTON)) {
        openPuzzle();
        return;
    }
    if (clicked && CheckCollisionPointRec(mouse, KNIGHT_GRAPH_BUTTON)) {
        openKnightGraph();
        return;
    }

    if (clicked) {
        int row = 0;
        int col = 0;
        if (boardSquareAt(mouse, row, col)) {
            handleBoardClick(row, col);
        }
    }
}

void ChessGUI::handleBoardClick(int row, int col) {
    if (game.isGameOver()) {
        uiMessage = "The game is over. Press Restart Game to play again.";
        return;
    }

    Piece* clicked = game.getBoard()->getPiece(row, col);

    if (selectedRow < 0) {
        if (clicked == nullptr) {
            uiMessage = "Select one of your pieces first.";
            return;
        }
        if (clicked->getColor() != game.getCurrentPlayer().getColor()) {
            uiMessage = "That piece belongs to ";
            if (clicked->getColor()) {
                uiMessage += "White";
            } else {
                uiMessage += "Black";
            }
            uiMessage += ". It is " +
                         game.getCurrentPlayer().getColorName() +
                         "'s turn.";
            return;
        }
        selectSquare(row, col);
        return;
    }

    if (row == selectedRow && col == selectedCol) {
        clearSelection();
        uiMessage = "";
        return;
    }

    // Clicking another friendly piece switches the selection.
    if (clicked != nullptr &&
        clicked->getColor() == game.getCurrentPlayer().getColor()) {
        selectSquare(row, col);
        return;
    }

    Piece* moving = game.getBoard()->getPiece(selectedRow, selectedCol);
    bool promotion = moving != nullptr &&
                     moving->getType() == PAWN &&
                     (row == 0 || row == 7);

    if (legalMoves[row][col] && promotion) {
        promotionActive = true;
        promotionFromRow = selectedRow;
        promotionFromCol = selectedCol;
        promotionToRow = row;
        promotionToCol = col;
        uiMessage = "";
        return;
    }

    bool moved = game.tryMove(selectedRow, selectedCol, row, col, '\0');
    if (moved) {
        lastMoveFromRow = selectedRow;
        lastMoveFromCol = selectedCol;
        lastMoveToRow = row;
        lastMoveToCol = col;
        clearSelection();
        uiMessage = "";
    } else {
        uiMessage = game.getLastMessage();
    }
}

void ChessGUI::selectSquare(int row, int col) {
    selectedRow = row;
    selectedCol = col;
    updateLegalMoves();
    uiMessage = "";
}

void ChessGUI::clearSelection() {
    selectedRow = -1;
    selectedCol = -1;
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            legalMoves[row][col] = false;
        }
    }
}

void ChessGUI::updateLegalMoves() {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            legalMoves[row][col] = false;
        }
    }

    if (selectedRow < 0 || selectedCol < 0) {
        return;
    }

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (row == selectedRow && col == selectedCol) {
                continue;
            }
            legalMoves[row][col] =
                game.isLegalMove(selectedRow, selectedCol, row, col);
        }
    }
}

void ChessGUI::restartGame() {
    game.restartGame();
    clearSelection();
    promotionActive = false;
    lastMoveFromRow = -1;
    lastMoveFromCol = -1;
    lastMoveToRow = -1;
    lastMoveToCol = -1;
    uiMessage = game.getLastMessage();
}

void ChessGUI::undoMove() {
    game.undoLastMove();
    clearSelection();
    promotionActive = false;
    lastMoveFromRow = -1;
    lastMoveFromCol = -1;
    lastMoveToRow = -1;
    lastMoveToCol = -1;
    uiMessage = game.getLastMessage();
}

void ChessGUI::openScores() {
    scoreRecordCount = game.getScoreRecords(scoreRecords, 256);
    scoresAlgorithm = INSERTION_SORT;
    leaderboardCount = game.buildLeaderboard(leaderboard, 64);
    Sorting::sort(leaderboard, leaderboardCount, scoresAlgorithm);
    scoresOpen = true;
    uiMessage = "";
}

void ChessGUI::applyScoreSort(SortAlgorithm algorithm) {
    scoresAlgorithm = algorithm;
    leaderboardCount = game.buildLeaderboard(leaderboard, 64);
    Sorting::sort(leaderboard, leaderboardCount, algorithm);
}

void ChessGUI::openPuzzle() {
    puzzleOpen = true;
    puzzleSize = 8;
    puzzleSolution = puzzle.solvePuzzle(puzzleSize);
    uiMessage = "";
}

void ChessGUI::openKnightGraph() {
    knightGraphOpen = true;
    runKnightBfs(4, 3);   // d4 is the example starting square.
    uiMessage = "";
}

void ChessGUI::runKnightBfs(int row, int col) {
    knightStartRow = row;
    knightStartCol = col;
    knightBfs = knightGraph.breadthFirstSearch(row, col);
}

void ChessGUI::applyPromotion(char piece) {
    if (!promotionActive) {
        return;
    }

    bool moved = game.tryMove(promotionFromRow, promotionFromCol,
                              promotionToRow, promotionToCol, piece);
    promotionActive = false;

    if (moved) {
        lastMoveFromRow = promotionFromRow;
        lastMoveFromCol = promotionFromCol;
        lastMoveToRow = promotionToRow;
        lastMoveToCol = promotionToCol;
        clearSelection();
        uiMessage = "";
    } else {
        uiMessage = game.getLastMessage();
        clearSelection();
    }
}

void ChessGUI::draw() const {
    BeginDrawing();
    ClearBackground(BACKGROUND_TOP);
    DrawRectangleGradientV(0, 0, 1000, 800,
                           BACKGROUND_TOP, BACKGROUND_BOTTOM);

    drawBoard();
    drawPanel();

    if (scoresOpen) {
        drawScoresOverlay();
    }
    if (puzzleOpen) {
        drawPuzzleOverlay();
    }
    if (knightGraphOpen) {
        drawKnightGraphOverlay();
    }
    if (promotionActive) {
        drawPromotionOverlay();
    }

    EndDrawing();
}

void ChessGUI::drawBoard() const {
    DrawRectangle(BOARD_X + 6, BOARD_Y + 8,
                  BOARD_PIXELS, BOARD_PIXELS, Color{0, 0, 0, 60});
    DrawRectangle(BOARD_X - 6, BOARD_Y - 6,
                  BOARD_PIXELS + 12, BOARD_PIXELS + 12, BOARD_FRAME);

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Color square = LIGHT_SQUARE;
            if ((row + col) % 2 != 0) {
                square = DARK_SQUARE;
            }
            DrawRectangleRec(squareRectangle(row, col), square);
        }
    }

    // Highlight the previous move.
    if (lastMoveFromRow >= 0) {
        DrawRectangleRec(squareRectangle(lastMoveFromRow, lastMoveFromCol),
                         LAST_MOVE_OVERLAY);
        DrawRectangleRec(squareRectangle(lastMoveToRow, lastMoveToCol),
                         LAST_MOVE_OVERLAY);
    }

    // Highlight the selected square.
    if (selectedRow >= 0) {
        DrawRectangleRec(squareRectangle(selectedRow, selectedCol),
                         SELECTED_OVERLAY);
    }

    // Highlight the king when the side to move is in check.
    if (game.isCurrentPlayerInCheck()) {
        bool white = game.getCurrentPlayer().getColor();
        int kingRow = game.getBoard()->findKingRow(white);
        int kingCol = game.getBoard()->findKingCol(white);
        if (kingRow >= 0 && kingCol >= 0) {
            DrawRectangleRec(squareRectangle(kingRow, kingCol),
                             CHECK_OVERLAY);
            DrawRectangleLinesEx(squareRectangle(kingRow, kingCol),
                                 3.0f, DANGER);
        }
    }

    // Subtle hover highlight.
    int hoverRow = -1;
    int hoverCol = -1;
    if (boardSquareAt(GetMousePosition(), hoverRow, hoverCol)) {
        if (!(hoverRow == selectedRow && hoverCol == selectedCol)) {
            DrawRectangleRec(squareRectangle(hoverRow, hoverCol),
                             Color{255, 255, 255, 20});
        }
    }

    // Pieces.
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Piece* piece = game.getBoard()->getPiece(row, col);
            if (piece != nullptr) {
                drawPiece(piece->getSymbol(), row, col);
            }
        }
    }

    // Legal destination markers.
    if (selectedRow >= 0) {
        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {
                if (!legalMoves[row][col]) {
                    continue;
                }
                Rectangle rect = squareRectangle(row, col);
                Vector2 center;
                center.x = rect.x + rect.width / 2.0f;
                center.y = rect.y + rect.height / 2.0f;
                if (game.getBoard()->getPiece(row, col) == nullptr) {
                    DrawCircle((int)center.x, (int)center.y, 9.0f, LEGAL_DOT);
                } else {
                    DrawRing(center, 28.0f, 32.0f,
                             0.0f, 360.0f, 32, CAPTURE_RING);
                }
            }
        }
    }

    // File and rank labels.
    for (int col = 0; col < 8; col++) {
        const char* file = TextFormat("%c", 'a' + col);
        int width = MeasureText(file, 14);
        DrawText(file,
                 BOARD_X + col * SQUARE_SIZE + (SQUARE_SIZE - width) / 2,
                 BOARD_Y + BOARD_PIXELS + 8, 14, MUTED_COLOR);
    }
    for (int row = 0; row < 8; row++) {
        const char* rank = TextFormat("%d", 8 - row);
        int width = MeasureText(rank, 14);
        DrawText(rank,
                 BOARD_X - 12 - width,
                 BOARD_Y + row * SQUARE_SIZE + (SQUARE_SIZE - 14) / 2,
                 14, MUTED_COLOR);
    }

    DrawRectangleLinesEx(
        Rectangle{(float)BOARD_X, (float)BOARD_Y,
                  (float)BOARD_PIXELS, (float)BOARD_PIXELS},
        2.0f, Color{60, 45, 32, 255});
}

void ChessGUI::drawPanel() const {
    DrawRectangleRounded(
        Rectangle{(float)PANEL_X, (float)PANEL_Y,
                  (float)PANEL_W, (float)PANEL_H},
        0.03f, 8, PANEL_BG);

    DrawText("TWO PLAYER CHESS", CONTENT_X, 60, 24, TEXT_COLOR);
    DrawText("Data Structures Project", CONTENT_X, 92, 13, MUTED_COLOR);
    DrawLine(CONTENT_X, 114, CONTENT_X + CONTENT_W, 114, CARD_BG);

    // Player scores.
    DrawRectangleRounded(
        Rectangle{(float)CONTENT_X, 130.0f, (float)CONTENT_W, 92.0f},
        0.12f, 8, CARD_BG);
    bool whiteTurn = !game.isGameOver() &&
                     game.getCurrentPlayer().getColor();
    bool blackTurn = !game.isGameOver() &&
                     !game.getCurrentPlayer().getColor();
    drawPlayerRow(game.getWhitePlayer(), 138, whiteTurn);
    drawPlayerRow(game.getBlackPlayer(), 178, blackTurn);

    // Turn and status.
    DrawRectangleRounded(
        Rectangle{(float)CONTENT_X, 230.0f, (float)CONTENT_W, 92.0f},
        0.12f, 8, CARD_BG);

    string turnText = "";
    if (game.isGameOver()) {
        turnText = "GAME OVER";
    } else {
        turnText = game.getCurrentPlayer().getColorName() + " to move";
    }
    Color turnColor = TEXT_COLOR;
    if (game.isGameOver()) {
        turnColor = DANGER;
    }
    DrawText(turnText.c_str(), CONTENT_X + 12, 242, 18, turnColor);

    bool check = game.isCurrentPlayerInCheck() && !game.isGameOver();
    bool hasMessage = !uiMessage.empty() ||
                      !game.getLastMessage().empty();
    Color statusColor = MUTED_COLOR;
    if (game.isGameOver()) {
        statusColor = COLOR_GOLD;
    } else if (check) {
        statusColor = DANGER;
    } else if (hasMessage) {
        statusColor = COLOR_ORANGE;
    }
    drawWrappedText(statusText(), CONTENT_X + 12, 268,
                    CONTENT_W - 24, 13, statusColor, 3);

    // Move history (singly linked list).
    DrawRectangleRounded(
        Rectangle{(float)CONTENT_X, 334.0f, (float)CONTENT_W, 166.0f},
        0.12f, 8, CARD_BG);
    DrawText("MOVE HISTORY (LINKED LIST)", CONTENT_X + 12, 344, 10,
             MUTED_COLOR);

    HistoryEntry entries[7];
    int count = game.getHistory()->getRecentEntries(entries, 7);
    if (count == 0) {
        DrawText("No moves yet.", CONTENT_X + 12, 366, 13, MUTED_COLOR);
    } else {
        int firstNumber = game.getHistory()->getTotalMoves() - count + 1;
        for (int i = 0; i < count; i++) {
            const char* line = TextFormat("%d. %s  %s",
                                          firstNumber + i,
                                          entries[i].isWhite ? "W" : "B",
                                          entries[i].notation.c_str());
            Color lineColor = Color{200, 205, 215, 255};
            if (entries[i].isWhite) {
                lineColor = TEXT_COLOR;
            }
            DrawText(line, CONTENT_X + 12, 366 + i * 18, 13, lineColor);
        }
    }

    // DSA information.
    DrawText(TextFormat("Repetition: %d   BST records: %d",
                        game.getCurrentRepetitionCount(),
                        game.getScoreRecordCount()),
             CONTENT_X, 510, 11, MUTED_COLOR);
    string rights = game.getCastlingRights();
    DrawText(TextFormat("Castling: %s   Halfmove: %d",
                        rights.c_str(), game.getHalfmoveClock()),
             CONTENT_X, 526, 11, MUTED_COLOR);

    drawButton(SCORES_BUTTON, "Scores", true, CARD_BG);
    drawButton(PUZZLE_BUTTON, "Puzzle", true, CARD_BG);
    drawButton(KNIGHT_GRAPH_BUTTON, "Graph", true, CARD_BG);

    drawButton(RESTART_BUTTON, "Restart Game", true, ACCENT);
    drawButton(UNDO_BUTTON, "Undo Move", game.canUndo(), CARD_BG);
    drawButton(EXIT_BUTTON, "Exit Game", true, Color{120, 55, 55, 255});
}

void ChessGUI::drawPlayerRow(Player player, int y, bool active) const {
    if (active) {
        DrawRectangleRounded(
            Rectangle{(float)CONTENT_X, (float)y,
                      (float)CONTENT_W, 34.0f},
            0.25f, 8, Color{52, 62, 48, 255});
        DrawRectangle(CONTENT_X + 6, y + 7, 3, 20, ACCENT);
    }

    DrawText(player.getColor() ? "WHITE" : "BLACK",
             CONTENT_X + 16, y + 3, 10, MUTED_COLOR);
    Color nameColor = Color{210, 214, 222, 255};
    if (active) {
        nameColor = TEXT_COLOR;
    }
    DrawText(player.getName().c_str(), CONTENT_X + 16, y + 15, 16,
             nameColor);

    const char* score = TextFormat("%.1f", player.getScore());
    int scoreWidth = MeasureText(score, 16);
    Color scoreColor = TEXT_COLOR;
    if (active) {
        scoreColor = ACCENT;
    }
    DrawText(score, CONTENT_X + CONTENT_W - 12 - scoreWidth, y + 15, 16,
             scoreColor);
}

void ChessGUI::drawPromotionOverlay() const {
    DrawRectangle(0, 0, 1000, 800, DIM);
    DrawRectangleRounded(
        Rectangle{300.0f, 290.0f, 400.0f, 220.0f},
        0.06f, 8, PANEL_BG);

    drawCenteredText("Choose promotion piece", 500, 310, 20, TEXT_COLOR);

    bool white = game.getCurrentPlayer().getColor();
    char choices[4] = {'Q', 'R', 'B', 'N'};
    for (int i = 0; i < 4; i++) {
        Rectangle rect = promotionButtonRect(i);
        bool hover = CheckCollisionPointRec(GetMousePosition(), rect);
        Color color = CARD_BG;
        if (hover) {
            color = ACCENT;
        }
        DrawRectangleRounded(rect, 0.2f, 8, color);

        char symbol = choices[i];
        if (!white) {
            symbol = symbol + 32;
        }
        Rectangle destination;
        destination.x = rect.x + 8.0f;
        destination.y = rect.y + 8.0f;
        destination.width = rect.width - 16.0f;
        destination.height = rect.height - 16.0f;
        drawPieceTexture(symbol, destination);
    }

    drawCenteredText("Click a piece, or press Esc to cancel.",
                     500, 448, 13, MUTED_COLOR);
}

void ChessGUI::drawScoresOverlay() const {
    DrawRectangle(0, 0, 1000, 800, DIM);
    DrawRectangleRounded(
        Rectangle{100.0f, 80.0f, 800.0f, 640.0f},
        0.04f, 8, PANEL_BG);

    DrawText("SCORE HISTORY", 130, 100, 22, TEXT_COLOR);
    DrawText("ScoreBST inorder traversal + hand-written leaderboard sort",
             130, 128, 13, MUTED_COLOR);

    // Left side: raw BST records in ascending order.
    DrawRectangleRounded(
        Rectangle{130.0f, 155.0f, 350.0f, 440.0f},
        0.04f, 8, CARD_BG);
    DrawText("SCORE BST (INORDER)", 145, 168, 14, ACCENT);

    if (scoreRecordCount == 0) {
        DrawText("No completed games yet.", 145, 195, 13, MUTED_COLOR);
    } else {
        int shown = scoreRecordCount;
        if (shown > 20) {
            shown = 20;
        }
        for (int i = 0; i < shown; i++) {
            ScoreRecord record = scoreRecords[i];
            const char* line = TextFormat("%.12s  %.1f  vs  %.12s  %s",
                                          record.playerName.c_str(),
                                          record.score,
                                          record.opponentName.c_str(),
                                          record.result.c_str());
            DrawText(line, 145, 195 + i * 18, 12, TEXT_COLOR);
        }
        if (scoreRecordCount > shown) {
            DrawText(TextFormat("+ %d more record(s)",
                                scoreRecordCount - shown),
                     145, 195 + shown * 18 + 6, 11, MUTED_COLOR);
        }
    }

    // Right side: aggregated and sorted leaderboard.
    DrawRectangleRounded(
        Rectangle{500.0f, 155.0f, 370.0f, 440.0f},
        0.04f, 8, CARD_BG);
    DrawText("LEADERBOARD", 515, 168, 14, ACCENT);
    DrawText(Sorting::algorithmName(scoresAlgorithm), 515, 186, 12,
             MUTED_COLOR);

    DrawText("Rank", 515, 210, 11, MUTED_COLOR);
    DrawText("Player", 550, 210, 11, MUTED_COLOR);
    DrawText("G", 690, 210, 11, MUTED_COLOR);
    DrawText("W", 715, 210, 11, MUTED_COLOR);
    DrawText("D", 740, 210, 11, MUTED_COLOR);
    DrawText("L", 765, 210, 11, MUTED_COLOR);
    DrawText("Pts", 790, 210, 11, MUTED_COLOR);

    if (leaderboardCount == 0) {
        DrawText("No completed games yet.", 515, 232, 13, MUTED_COLOR);
    } else {
        int shown = leaderboardCount;
        if (shown > 17) {
            shown = 17;
        }
        for (int i = 0; i < shown; i++) {
            int y = 232 + i * 20;
            LeaderboardEntry entry = leaderboard[i];
            DrawText(TextFormat("%d.", i + 1), 515, y, 13, TEXT_COLOR);
            DrawText(TextFormat("%.14s", entry.name.c_str()),
                     550, y, 13, TEXT_COLOR);
            DrawText(TextFormat("%d", entry.games),
                     690, y, 13, TEXT_COLOR);
            DrawText(TextFormat("%d", entry.wins),
                     715, y, 13, TEXT_COLOR);
            DrawText(TextFormat("%d", entry.draws),
                     740, y, 13, TEXT_COLOR);
            DrawText(TextFormat("%d", entry.losses),
                     765, y, 13, TEXT_COLOR);
            DrawText(TextFormat("%.1f", entry.totalScore),
                     790, y, 13, TEXT_COLOR);
        }
        if (leaderboardCount > shown) {
            DrawText(TextFormat("+ %d more player(s)",
                                leaderboardCount - shown),
                     515, 232 + shown * 20 + 4, 11, MUTED_COLOR);
        }
    }

    const char* labels[3] = {"Bubble", "Insertion", "Selection"};
    SortAlgorithm algorithms[3] = {
        BUBBLE_SORT, INSERTION_SORT, SELECTION_SORT
    };
    for (int i = 0; i < 3; i++) {
        Color color = CARD_BG;
        if (scoresAlgorithm == algorithms[i]) {
            color = ACCENT;
        }
        drawButton(scoreSortButton(i), labels[i], true, color);
    }

    drawButton(SCORES_CLOSE_BUTTON, "Close", true, CARD_BG);
}

void ChessGUI::drawPuzzleOverlay() const {
    DrawRectangle(0, 0, 1000, 800, DIM);
    DrawRectangleRounded(
        Rectangle{250.0f, 80.0f, 500.0f, 640.0f},
        0.04f, 8, PANEL_BG);

    DrawText("N-QUEENS PUZZLE", 280, 100, 22, TEXT_COLOR);
    DrawText("Recursion + backtracking (ChessPuzzle class)",
             280, 128, 13, MUTED_COLOR);

    for (int i = 0; i < 5; i++) {
        int size = 4 + i;
        Color color = CARD_BG;
        if (puzzleSize == size) {
            color = ACCENT;
        }
        drawButton(puzzleSizeButton(i), TextFormat("%d", size), true, color);
    }

    const int boardX = 310;
    const int boardY = 190;
    const int boardPixels = 380;
    int n = puzzleSize;
    if (puzzleSolution.size > 0) {
        n = puzzleSolution.size;
    }
    if (n < 1) {
        n = 1;
    }
    float square = (float)boardPixels / (float)n;

    DrawRectangle(boardX - 3, boardY - 3,
                  boardPixels + 6, boardPixels + 6, BOARD_FRAME);
    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            Color color = LIGHT_SQUARE;
            if ((row + col) % 2 != 0) {
                color = DARK_SQUARE;
            }
            DrawRectangle((int)(boardX + col * square),
                          (int)(boardY + row * square),
                          (int)square + 1, (int)square + 1, color);
        }
    }

    if (puzzleSolution.hasSolution) {
        for (int row = 0; row < n; row++) {
            int col = puzzleSolution.queenCol[row];
            if (col < 0) {
                continue;
            }
            float x = boardX + col * square;
            float y = boardY + row * square;
            float padding = square * 0.12f;
            Rectangle destination;
            destination.x = x + padding;
            destination.y = y + padding;
            destination.width = square - 2 * padding;
            destination.height = square - 2 * padding;
            drawPieceTexture('Q', destination);
        }
    }

    DrawText(TextFormat("Solutions: %d", puzzleSolution.solutionCount),
             310, 585, 15, TEXT_COLOR);
    DrawText(TextFormat("Recursive calls: %d",
                        puzzleSolution.recursiveCalls),
             310, 605, 13, MUTED_COLOR);
    drawWrappedText(
        "Each queen is placed row by row; unsafe columns are skipped and undone.",
        310, 625, 380, 12, MUTED_COLOR, 2);

    drawButton(PUZZLE_CLOSE_BUTTON, "Close", true, CARD_BG);
}

void ChessGUI::drawKnightGraphOverlay() const {
    DrawRectangle(0, 0, 1000, 800, DIM);
    DrawRectangleRounded(
        Rectangle{100.0f, 80.0f, 800.0f, 640.0f},
        0.04f, 8, PANEL_BG);

    DrawText("KNIGHT MOVE GRAPH", 130, 100, 22, TEXT_COLOR);
    DrawText("64 vertices (a1-h8), edges are legal knight moves, BFS traversal",
             130, 128, 13, MUTED_COLOR);

    // visitNumber[vertex] is the position of that square in the BFS order.
    int visitNumber[KNIGHT_GRAPH_VERTICES];
    for (int i = 0; i < KNIGHT_GRAPH_VERTICES; i++) {
        visitNumber[i] = -1;
    }
    for (int i = 0; i < knightBfs.visitedCount; i++) {
        visitNumber[knightBfs.visitOrder[i]] = i + 1;
    }

    // Miniature 8x8 board. Clicking a square runs BFS from that square.
    DrawRectangle(KNIGHT_BOARD_X - 4, KNIGHT_BOARD_Y - 4,
                  KNIGHT_SQUARE_SIZE * 8 + 8,
                  KNIGHT_SQUARE_SIZE * 8 + 8, BOARD_FRAME);

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Rectangle rect = knightGraphSquareRectangle(row, col);
            Color squareColor = LIGHT_SQUARE;
            if ((row + col) % 2 != 0) {
                squareColor = DARK_SQUARE;
            }
            DrawRectangleRec(rect, squareColor);

            int vertex = knightGraph.getVertex(row, col);
            int number = visitNumber[vertex];
            if (number > 0) {
                Color numberColor = Color{60, 45, 32, 255};
                if ((row + col) % 2 != 0) {
                    numberColor = TEXT_COLOR;
                }
                const char* text = TextFormat("%d", number);
                int width = MeasureText(text, 12);
                DrawText(text,
                         (int)(rect.x + (rect.width - width) / 2.0f),
                         (int)(rect.y + (rect.height - 12) / 2.0f),
                         12, numberColor);
            }

            if (row == knightStartRow && col == knightStartCol) {
                DrawRectangleRec(rect, Color{230, 190, 100, 70});
                DrawRectangleLinesEx(rect, 3.0f, COLOR_GOLD);
            }
        }
    }

    // File and rank labels.
    for (int col = 0; col < 8; col++) {
        const char* file = TextFormat("%c", 'a' + col);
        int width = MeasureText(file, 11);
        DrawText(file,
                 KNIGHT_BOARD_X + col * KNIGHT_SQUARE_SIZE +
                 (KNIGHT_SQUARE_SIZE - width) / 2,
                 KNIGHT_BOARD_Y + KNIGHT_SQUARE_SIZE * 8 + 5,
                 11, MUTED_COLOR);
    }
    for (int row = 0; row < 8; row++) {
        const char* rank = TextFormat("%d", 8 - row);
        int width = MeasureText(rank, 11);
        DrawText(rank,
                 KNIGHT_BOARD_X - 10 - width,
                 KNIGHT_BOARD_Y + row * KNIGHT_SQUARE_SIZE +
                 (KNIGHT_SQUARE_SIZE - 11) / 2,
                 11, MUTED_COLOR);
    }

    DrawText("Numbers = BFS order. Gold = start. Click a square to rerun.",
             KNIGHT_BOARD_X, KNIGHT_BOARD_Y + KNIGHT_SQUARE_SIZE * 8 + 24,
             11, MUTED_COLOR);

    // Right side: start square, adjacency list, and BFS visit order.
    int startVertex = knightBfs.startVertex;
    int startRow = knightGraph.getRow(startVertex);
    int startCol = knightGraph.getCol(startVertex);

    DrawText(TextFormat("Start: %c%d", 'a' + startCol, 8 - startRow),
             520, 160, 20, TEXT_COLOR);
    DrawText(TextFormat("Knight connections: %d",
                        knightGraph.getDegree(startVertex)),
             520, 190, 13, MUTED_COLOR);

    string neighborText = "";
    for (int i = 0; i < knightGraph.getDegree(startVertex); i++) {
        if (i > 0) {
            neighborText += ", ";
        }
        int neighbor = knightGraph.getNeighbor(startVertex, i);
        int neighborRow = knightGraph.getRow(neighbor);
        int neighborCol = knightGraph.getCol(neighbor);
        neighborText += (char)('a' + neighborCol);
        neighborText += (char)('8' - neighborRow);
    }
    if (neighborText == "") {
        neighborText = "(none)";
    }
    DrawText("Adjacency list:", 520, 218, 13, ACCENT);
    DrawText(neighborText.c_str(), 520, 238, 13, TEXT_COLOR);

    DrawText("BFS visit order:", 520, 268, 13, ACCENT);
    for (int i = 0; i < knightBfs.visitedCount; i++) {
        int vertex = knightBfs.visitOrder[i];
        int row = knightGraph.getRow(vertex);
        int col = knightGraph.getCol(vertex);
        int line = i / 8;
        int position = i % 8;
        DrawText(TextFormat("%d.%c%d", i + 1, 'a' + col, 8 - row),
                 520 + position * 42, 290 + line * 18, 10, TEXT_COLOR);
    }

    DrawText(TextFormat("Visited vertices: %d / 64", knightBfs.visitedCount),
             520, 450, 13, TEXT_COLOR);
    DrawText("Visited array: bool visited[64]", 520, 472, 12, MUTED_COLOR);
    DrawText("Queue: array-based (front / rear)", 520, 490, 12, MUTED_COLOR);
    DrawText("Time O(V + E)   Space O(V)", 520, 508, 12, MUTED_COLOR);
    DrawText("Corners have degree 2; central squares up to 8.",
             520, 535, 12, MUTED_COLOR);

    // Small explanation card for the viva.
    DrawRectangleRounded(
        Rectangle{140.0f, 575.0f, 336.0f, 80.0f},
        0.08f, 8, CARD_BG);
    DrawText("BFS (queue + visited array)", 152, 585, 12, ACCENT);
    DrawText("1. Mark the start visited and enqueue it.",
             152, 603, 11, MUTED_COLOR);
    DrawText("2. Dequeue a vertex and add it to the order.",
             152, 619, 11, MUTED_COLOR);
    DrawText("3. Enqueue every unvisited neighbour.",
             152, 635, 11, MUTED_COLOR);

    drawButton(KNIGHT_GRAPH_CLOSE_BUTTON, "Close", true, CARD_BG);
}

void ChessGUI::drawButton(Rectangle rect, const char* label, bool enabled,
                          Color baseColor) const {
    bool hover = enabled && CheckCollisionPointRec(GetMousePosition(), rect);
    Color color = baseColor;
    if (!enabled) {
        color = Color{48, 52, 62, 255};
    } else if (hover) {
        color = lighten(baseColor, 22);
    }

    DrawRectangleRounded(rect, 0.25f, 8, color);

    Color textColor = TEXT_COLOR;
    if (!enabled) {
        textColor = Color{105, 110, 122, 255};
    }
    int fontSize = 16;
    int width = MeasureText(label, fontSize);
    DrawText(label,
             (int)(rect.x + (rect.width - width) / 2.0f),
             (int)(rect.y + (rect.height - fontSize) / 2.0f),
             fontSize, textColor);
}

bool ChessGUI::boardSquareAt(Vector2 mouse, int& row, int& col) const {
    if (mouse.x < BOARD_X || mouse.x >= BOARD_X + BOARD_PIXELS ||
        mouse.y < BOARD_Y || mouse.y >= BOARD_Y + BOARD_PIXELS) {
        return false;
    }
    col = (int)((mouse.x - BOARD_X) / SQUARE_SIZE);
    row = (int)((mouse.y - BOARD_Y) / SQUARE_SIZE);
    return true;
}

Rectangle ChessGUI::squareRectangle(int row, int col) const {
    Rectangle rect;
    rect.x = (float)(BOARD_X + col * SQUARE_SIZE);
    rect.y = (float)(BOARD_Y + row * SQUARE_SIZE);
    rect.width = (float)SQUARE_SIZE;
    rect.height = (float)SQUARE_SIZE;
    return rect;
}

bool ChessGUI::knightGraphSquareAt(Vector2 mouse, int& row, int& col) const {
    int boardPixels = KNIGHT_SQUARE_SIZE * 8;
    if (mouse.x < KNIGHT_BOARD_X ||
        mouse.x >= KNIGHT_BOARD_X + boardPixels ||
        mouse.y < KNIGHT_BOARD_Y ||
        mouse.y >= KNIGHT_BOARD_Y + boardPixels) {
        return false;
    }
    col = (int)((mouse.x - KNIGHT_BOARD_X) / KNIGHT_SQUARE_SIZE);
    row = (int)((mouse.y - KNIGHT_BOARD_Y) / KNIGHT_SQUARE_SIZE);
    return true;
}

Rectangle ChessGUI::knightGraphSquareRectangle(int row, int col) const {
    Rectangle rect;
    rect.x = (float)(KNIGHT_BOARD_X + col * KNIGHT_SQUARE_SIZE);
    rect.y = (float)(KNIGHT_BOARD_Y + row * KNIGHT_SQUARE_SIZE);
    rect.width = (float)KNIGHT_SQUARE_SIZE;
    rect.height = (float)KNIGHT_SQUARE_SIZE;
    return rect;
}

string ChessGUI::statusText() const {
    if (game.isGameOver()) {
        return game.getGameResult();
    }
    if (!uiMessage.empty()) {
        return uiMessage;
    }
    if (!game.getLastMessage().empty()) {
        return game.getLastMessage();
    }
    if (game.isCurrentPlayerInCheck()) {
        return "Check! You must make a move that removes the check.";
    }
    return "Select one of your pieces, then click a highlighted square.";
}

Color ChessGUI::lighten(Color color, int amount) const {
    int r = color.r + amount;
    int g = color.g + amount;
    int b = color.b + amount;
    if (r > 255) {
        r = 255;
    }
    if (g > 255) {
        g = 255;
    }
    if (b > 255) {
        b = 255;
    }

    Color result;
    result.r = (unsigned char)r;
    result.g = (unsigned char)g;
    result.b = (unsigned char)b;
    result.a = color.a;
    return result;
}

void ChessGUI::drawCenteredText(const char* text, int centerX, int y,
                                int fontSize, Color color) const {
    int width = MeasureText(text, fontSize);
    DrawText(text, centerX - width / 2, y, fontSize, color);
}

void ChessGUI::drawWrappedText(string text, int x, int y, int maxWidth,
                               int fontSize, Color color, int maxLines) const {
    string line = "";
    int lines = 0;
    int start = 0;

    while (start < (int)text.length() && lines < maxLines) {
        int end = start;
        while (end < (int)text.length() && text[end] != ' ') {
            end++;
        }

        string word = "";
        for (int i = start; i < end; i++) {
            word += text[i];
        }

        string candidate = line;
        if (candidate != "") {
            candidate += " ";
        }
        candidate += word;

        if (MeasureText(candidate.c_str(), fontSize) > maxWidth &&
            line != "") {
            DrawText(line.c_str(), x, y, fontSize, color);
            y += fontSize + 3;
            lines++;
            line = word;
        } else {
            line = candidate;
        }

        start = end + 1;
    }

    if (line != "" && lines < maxLines) {
        DrawText(line.c_str(), x, y, fontSize, color);
    }
}

Rectangle ChessGUI::promotionButtonRect(int index) const {
    Rectangle rect;
    rect.x = (float)(316 + index * 90);
    rect.y = 350.0f;
    rect.width = 76.0f;
    rect.height = 76.0f;
    return rect;
}

Rectangle ChessGUI::puzzleSizeButton(int index) const {
    Rectangle rect;
    rect.x = (float)(330 + index * 68);
    rect.y = 150.0f;
    rect.width = 60.0f;
    rect.height = 30.0f;
    return rect;
}

Rectangle ChessGUI::scoreSortButton(int index) const {
    Rectangle rect;
    rect.x = (float)(500 + index * 110);
    rect.y = 610.0f;
    rect.width = 100.0f;
    rect.height = 32.0f;
    return rect;
}
