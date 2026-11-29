#include "Bishop.h"
#include "ChessBoard.h"

Bishop::Bishop(bool white) : Piece(white ? 'B' : 'b', white) {
}

PieceType Bishop::getType() const {
    return BISHOP;
}

Piece* Bishop::clone() const {
    return new Bishop(*this);
}

bool Bishop::isValidMove(int startRow, int startCol,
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

    if (rowDiff != colDiff) {
        return false;
    }

    Piece* destination = board.getPiece(endRow, endCol);
    if (destination != nullptr && destination->getColor() == white) {
        return false;
    }

    return board.isPathClear(startRow, startCol, endRow, endCol);
}
