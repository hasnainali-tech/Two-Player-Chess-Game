#include "Queen.h"
#include "ChessBoard.h"

Queen::Queen(bool white) : Piece(white ? 'Q' : 'q', white) {
}

PieceType Queen::getType() const {
    return QUEEN;
}

Piece* Queen::clone() const {
    return new Queen(*this);
}

bool Queen::isValidMove(int startRow, int startCol,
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

    bool straight = (startRow == endRow || startCol == endCol);
    bool diagonal = (rowDiff == colDiff);
    if (!straight && !diagonal) {
        return false;
    }

    Piece* destination = board.getPiece(endRow, endCol);
    if (destination != nullptr && destination->getColor() == white) {
        return false;
    }

    return board.isPathClear(startRow, startCol, endRow, endCol);
}
