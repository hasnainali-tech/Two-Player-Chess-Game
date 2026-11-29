#include "Knight.h"
#include "ChessBoard.h"

Knight::Knight(bool white) : Piece(white ? 'N' : 'n', white) {
}

PieceType Knight::getType() const {
    return KNIGHT;
}

Piece* Knight::clone() const {
    return new Knight(*this);
}

bool Knight::isValidMove(int startRow, int startCol,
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

    // Knights are the only pieces that jump; no path check is needed.
    if (!((rowDiff == 2 && colDiff == 1) ||
          (rowDiff == 1 && colDiff == 2))) {
        return false;
    }

    Piece* destination = board.getPiece(endRow, endCol);
    if (destination != nullptr && destination->getColor() == white) {
        return false;
    }

    return true;
}
