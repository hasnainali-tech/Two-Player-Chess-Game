#include "King.h"
#include "ChessBoard.h"

King::King(bool white) : Piece(white ? 'K' : 'k', white) {
}

PieceType King::getType() const {
    return KING;
}

Piece* King::clone() const {
    return new King(*this);
}

bool King::isValidMove(int startRow, int startCol,
                       int endRow, int endCol,
                       const ChessBoard& board) const {
    if (!board.isInsideBoard(startRow, startCol) ||
        !board.isInsideBoard(endRow, endCol)) {
        return false;
    }
    if (startRow == endRow && startCol == endCol) {
        return false;
    }

    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;
    if (rowDiff < 0) {
        rowDiff = -rowDiff;
    }
    if (colDiff < 0) {
        colDiff = -colDiff;
    }

    // Normal king move: one square in any direction.
    if (rowDiff <= 1 && colDiff <= 1) {
        Piece* destination = board.getPiece(endRow, endCol);
        if (destination != nullptr && destination->getColor() == white) {
            return false;
        }
        // The king may not move onto an attacked square.
        return !board.isSquareAttacked(endRow, endCol, !white);
    }

    // Castling: the king moves two squares horizontally.
    if (rowDiff != 0 || colDiff != 2 || hasMoved()) {
        return false;
    }

    bool kingSide = endCol > startCol;
    int rookCol = kingSide ? 7 : 0;
    int rookEndCol = kingSide ? 5 : 3;

    Piece* rook = board.getPiece(startRow, rookCol);
    if (rook == nullptr || rook->getType() != ROOK ||
        rook->getColor() != white || rook->hasMoved()) {
        return false;
    }

    // Every square between the king and the rook must be empty.
    int firstCol = kingSide ? startCol + 1 : rookCol + 1;
    int lastCol = kingSide ? rookCol - 1 : startCol - 1;
    for (int col = firstCol; col <= lastCol; col++) {
        if (!board.isEmpty(startRow, col)) {
            return false;
        }
    }

    if (!board.isEmpty(startRow, rookEndCol)) {
        return false;
    }

    // The king may not castle out of, through, or into check.
    if (board.isSquareAttacked(startRow, startCol, !white)) {
        return false;
    }
    int transitCol = startCol + (kingSide ? 1 : -1);
    if (board.isSquareAttacked(startRow, transitCol, !white)) {
        return false;
    }
    if (board.isSquareAttacked(endRow, endCol, !white)) {
        return false;
    }

    return true;
}
