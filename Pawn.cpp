#include "Pawn.h"
#include "ChessBoard.h"

Pawn::Pawn(bool white) : Piece(white ? 'P' : 'p', white) {
}

PieceType Pawn::getType() const {
    return PAWN;
}

Piece* Pawn::clone() const {
    return new Pawn(*this);
}

bool Pawn::isValidMove(int startRow, int startCol,
                       int endRow, int endCol,
                       const ChessBoard& board) const {
    if (!board.isInsideBoard(startRow, startCol) ||
        !board.isInsideBoard(endRow, endCol)) {
        return false;
    }
    if (startRow == endRow && startCol == endCol) {
        return false;
    }

    int direction = white ? -1 : 1;   // White moves toward row 0.
    int startRank = white ? 6 : 1;

    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;
    if (colDiff < 0) {
        colDiff = -colDiff;
    }

    // One square forward.
    if (colDiff == 0 && rowDiff == direction) {
        return board.isEmpty(endRow, endCol);
    }

    // Two squares forward from the starting rank.
    if (colDiff == 0 && rowDiff == 2 * direction &&
        startRow == startRank && !hasMoved()) {
        int middleRow = startRow + direction;
        return board.isEmpty(middleRow, startCol) &&
               board.isEmpty(endRow, endCol);
    }

    // Diagonal capture.
    if (colDiff == 1 && rowDiff == direction) {
        Piece* destination = board.getPiece(endRow, endCol);
        if (destination != nullptr && destination->getColor() != white) {
            return true;
        }

        // En passant: the destination is empty but is the current target,
        // and the enemy pawn that just advanced two squares sits beside us.
        if (destination == nullptr &&
            board.getEnPassantRow() == endRow &&
            board.getEnPassantCol() == endCol) {
            Piece* capturedPawn = board.getPiece(startRow, endCol);
            if (capturedPawn != nullptr &&
                capturedPawn->getType() == PAWN &&
                capturedPawn->getColor() != white) {
                return true;
            }
        }
    }

    return false;
}
