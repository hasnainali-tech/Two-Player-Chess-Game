#include "ChessBoard.h"

using namespace std;

ChessBoard::ChessBoard() {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            board[row][col] = nullptr;
        }
    }
    enPassantRow = -1;
    enPassantCol = -1;
    initializeBoard();
}

ChessBoard::ChessBoard(const ChessBoard& other) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            board[row][col] = nullptr;
        }
    }

    enPassantRow = other.enPassantRow;
    enPassantCol = other.enPassantCol;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (other.board[row][col] != nullptr) {
                board[row][col] = other.board[row][col]->clone();
            }
        }
    }
}

ChessBoard& ChessBoard::operator=(const ChessBoard& other) {
    if (this == &other) {
        return *this;
    }

    clearBoard();
    enPassantRow = other.enPassantRow;
    enPassantCol = other.enPassantCol;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (other.board[row][col] != nullptr) {
                board[row][col] = other.board[row][col]->clone();
            }
        }
    }
    return *this;
}

ChessBoard::~ChessBoard() {
    clearBoard();
}

void ChessBoard::initializeBoard() {
    clearBoard();

    PieceType backRank[8] = {
        ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK
    };

    for (int col = 0; col < 8; col++) {
        board[0][col] = createPiece(backRank[col], false);
        board[1][col] = createPiece(PAWN, false);
        board[6][col] = createPiece(PAWN, true);
        board[7][col] = createPiece(backRank[col], true);
    }
}

void ChessBoard::clearBoard() {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (board[row][col] != nullptr) {
                delete board[row][col];
                board[row][col] = nullptr;
            }
        }
    }
    clearEnPassant();
}

Piece* ChessBoard::getPiece(int row, int col) const {
    if (!isInsideBoard(row, col)) {
        return nullptr;
    }
    return board[row][col];
}

bool ChessBoard::isInsideBoard(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

bool ChessBoard::isEmpty(int row, int col) const {
    return isInsideBoard(row, col) && board[row][col] == nullptr;
}

Piece* ChessBoard::releasePiece(int row, int col) {
    if (!isInsideBoard(row, col)) {
        return nullptr;
    }
    Piece* piece = board[row][col];
    board[row][col] = nullptr;
    return piece;
}

void ChessBoard::placePiece(int row, int col, Piece* piece) {
    if (!isInsideBoard(row, col)) {
        delete piece;
        return;
    }
    if (board[row][col] != nullptr) {
        delete board[row][col];
    }
    board[row][col] = piece;
}

void ChessBoard::removePiece(int row, int col) {
    if (isInsideBoard(row, col) && board[row][col] != nullptr) {
        delete board[row][col];
        board[row][col] = nullptr;
    }
}

bool ChessBoard::isPathClear(int startRow, int startCol,
                             int endRow, int endCol) const {
    if (!isInsideBoard(startRow, startCol) ||
        !isInsideBoard(endRow, endCol)) {
        return false;
    }
    if (startRow == endRow && startCol == endCol) {
        return true;
    }

    int rowStep = 0;
    int colStep = 0;
    if (endRow < startRow) {
        rowStep = -1;
    }
    if (endRow > startRow) {
        rowStep = 1;
    }
    if (endCol < startCol) {
        colStep = -1;
    }
    if (endCol > startCol) {
        colStep = 1;
    }

    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;
    if (rowDiff < 0) {
        rowDiff = -rowDiff;
    }
    if (colDiff < 0) {
        colDiff = -colDiff;
    }

    // The path must be straight or exactly diagonal.
    if (!(rowStep == 0 || colStep == 0 || rowDiff == colDiff)) {
        return false;
    }

    int row = startRow + rowStep;
    int col = startCol + colStep;
    while (row != endRow || col != endCol) {
        if (!isInsideBoard(row, col) || board[row][col] != nullptr) {
            return false;
        }
        row += rowStep;
        col += colStep;
    }
    return true;
}

bool ChessBoard::isValidMove(int startRow, int startCol,
                             int endRow, int endCol) const {
    if (!isInsideBoard(startRow, startCol) ||
        !isInsideBoard(endRow, endCol)) {
        return false;
    }
    Piece* piece = getPiece(startRow, startCol);
    if (piece == nullptr) {
        return false;
    }
    return piece->isValidMove(startRow, startCol, endRow, endCol, *this);
}

bool ChessBoard::movePiece(int startRow, int startCol,
                           int endRow, int endCol) {
    if (!isValidMove(startRow, startCol, endRow, endCol)) {
        return false;
    }

    Piece* piece = releasePiece(startRow, startCol);
    if (piece == nullptr) {
        return false;
    }
    piece->markMoved();
    placePiece(endRow, endCol, piece);
    return true;
}

int ChessBoard::getEnPassantRow() const {
    return enPassantRow;
}

int ChessBoard::getEnPassantCol() const {
    return enPassantCol;
}

void ChessBoard::setEnPassant(int row, int col) {
    enPassantRow = row;
    enPassantCol = col;
}

void ChessBoard::clearEnPassant() {
    enPassantRow = -1;
    enPassantCol = -1;
}

bool ChessBoard::isSquareAttacked(int row, int col, bool byWhite) const {
    if (!isInsideBoard(row, col)) {
        return false;
    }

    // Pawn attacks. White pawns attack upward (toward row 0), so a white
    // pawn attacking (row, col) must be on row + 1.
    int pawnRow = byWhite ? row + 1 : row - 1;
    for (int dc = -1; dc <= 1; dc += 2) {
        Piece* piece = getPiece(pawnRow, col + dc);
        if (piece != nullptr && piece->getColor() == byWhite &&
            piece->getType() == PAWN) {
            return true;
        }
    }

    // Knight attacks.
    int knightOffsets[8][2] = {
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
        {1, -2}, {1, 2}, {2, -1}, {2, 1}
    };
    for (int i = 0; i < 8; i++) {
        Piece* piece = getPiece(row + knightOffsets[i][0],
                                col + knightOffsets[i][1]);
        if (piece != nullptr && piece->getColor() == byWhite &&
            piece->getType() == KNIGHT) {
            return true;
        }
    }

    // Adjacent enemy king.
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            Piece* piece = getPiece(row + dr, col + dc);
            if (piece != nullptr && piece->getColor() == byWhite &&
                piece->getType() == KING) {
                return true;
            }
        }
    }

    // Sliding attacks: orthogonal (rook or queen).
    int orthogonal[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int i = 0; i < 4; i++) {
        int r = row + orthogonal[i][0];
        int c = col + orthogonal[i][1];
        while (isInsideBoard(r, c)) {
            Piece* piece = getPiece(r, c);
            if (piece != nullptr) {
                if (piece->getColor() == byWhite &&
                    (piece->getType() == ROOK ||
                     piece->getType() == QUEEN)) {
                    return true;
                }
                break;
            }
            r += orthogonal[i][0];
            c += orthogonal[i][1];
        }
    }

    // Sliding attacks: diagonal (bishop or queen).
    int diagonal[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    for (int i = 0; i < 4; i++) {
        int r = row + diagonal[i][0];
        int c = col + diagonal[i][1];
        while (isInsideBoard(r, c)) {
            Piece* piece = getPiece(r, c);
            if (piece != nullptr) {
                if (piece->getColor() == byWhite &&
                    (piece->getType() == BISHOP ||
                     piece->getType() == QUEEN)) {
                    return true;
                }
                break;
            }
            r += diagonal[i][0];
            c += diagonal[i][1];
        }
    }

    return false;
}

int ChessBoard::findKingRow(bool white) const {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Piece* piece = getPiece(row, col);
            if (piece != nullptr && piece->getColor() == white &&
                piece->getType() == KING) {
                return row;
            }
        }
    }
    return -1;
}

int ChessBoard::findKingCol(bool white) const {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Piece* piece = getPiece(row, col);
            if (piece != nullptr && piece->getColor() == white &&
                piece->getType() == KING) {
                return col;
            }
        }
    }
    return -1;
}

string ChessBoard::castlingRights() const {
    string rights = "";

    Piece* whiteKing = getPiece(7, 4);
    if (whiteKing != nullptr && whiteKing->getColor() &&
        !whiteKing->hasMoved() && whiteKing->getType() == KING) {
        Piece* kingRook = getPiece(7, 7);
        if (kingRook != nullptr && kingRook->getColor() &&
            kingRook->getType() == ROOK && !kingRook->hasMoved()) {
            rights += 'K';
        }
        Piece* queenRook = getPiece(7, 0);
        if (queenRook != nullptr && queenRook->getColor() &&
            queenRook->getType() == ROOK && !queenRook->hasMoved()) {
            rights += 'Q';
        }
    }

    Piece* blackKing = getPiece(0, 4);
    if (blackKing != nullptr && !blackKing->getColor() &&
        !blackKing->hasMoved() && blackKing->getType() == KING) {
        Piece* kingRook = getPiece(0, 7);
        if (kingRook != nullptr && !kingRook->getColor() &&
            kingRook->getType() == ROOK && !kingRook->hasMoved()) {
            rights += 'k';
        }
        Piece* queenRook = getPiece(0, 0);
        if (queenRook != nullptr && !queenRook->getColor() &&
            queenRook->getType() == ROOK && !queenRook->hasMoved()) {
            rights += 'q';
        }
    }

    if (rights == "") {
        return "-";
    }
    return rights;
}

string ChessBoard::positionKey(bool whiteToMove) const {
    string key = "";

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (board[row][col] != nullptr) {
                key += board[row][col]->getSymbol();
            } else {
                key += '.';
            }
        }
    }

    key += '|';
    key += whiteToMove ? 'w' : 'b';
    key += '|';
    key += castlingRights();
    key += '|';

    // Include the en-passant target only when a pawn of the side to move
    // could actually capture on it.
    bool epAvailable = false;
    if (enPassantRow >= 0 && enPassantCol >= 0) {
        int pawnRow = whiteToMove ? enPassantRow + 1 : enPassantRow - 1;
        for (int dc = -1; dc <= 1; dc += 2) {
            Piece* pawn = getPiece(pawnRow, enPassantCol + dc);
            if (pawn != nullptr && pawn->getColor() == whiteToMove &&
                pawn->getType() == PAWN) {
                epAvailable = true;
                break;
            }
        }
    }

    if (epAvailable) {
        key += (char)('a' + enPassantCol);
        key += (char)('8' - enPassantRow);
    } else {
        key += '-';
    }

    return key;
}
