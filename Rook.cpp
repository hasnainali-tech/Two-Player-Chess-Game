#include "Rook.h"
#include "ChessBoard.h"

Rook::Rook(bool white) : Piece(white ? 'R' : 'r', white) {
}

PieceType Rook::getType() const {
    return ROOK;
}

Piece* Rook::clone() const {
    return new Rook(*this);
}

bool Rook::isValidMove(int startRow, int startCol,
                       int endRow, int endCol,
                       const ChessBoard& board) const {
    if (!board.isInsideBoard(startRow, startCol) ||
        !board.isInsideBoard(endRow, endCol)) {
        return false;
    }
    if (startRow == endRow && startCol == endCol) {
        return false;
    }

    // Rooks move only horizontally or vertically.
    if (startRow != endRow && startCol != endCol) {
        return false;
    }

    Piece* destination = board.getPiece(endRow, endCol);
    if (destination != nullptr && destination->getColor() == white) {
        return false;
    }

    return board.isPathClear(startRow, startCol, endRow, endCol);
}
