#include "Move.h"
#include "ChessBoard.h"

Move::Move() {
    startRow = -1;
    startCol = -1;
    endRow = -1;
    endCol = -1;

    movingType = NONE;
    movingWasWhite = true;

    isCapture = false;
    isEnPassant = false;
    isCastling = false;
    isKingsideCastle = false;
    promotionType = NONE;

    capturedRow = -1;
    capturedCol = -1;
    capturedType = NONE;
    capturedWasWhite = true;
    capturedHadMoved = false;

    rookStartRow = -1;
    rookStartCol = -1;
    rookEndRow = -1;
    rookEndCol = -1;

    movingHadMovedBefore = false;
    rookHadMovedBefore = false;

    previousEnPassantRow = -1;
    previousEnPassantCol = -1;
    newEnPassantRow = -1;
    newEnPassantCol = -1;

    previousHalfmoveClock = 0;
    prepared = false;
}

Move::Move(int startRow, int startCol, int endRow, int endCol) : Move() {
    this->startRow = startRow;
    this->startCol = startCol;
    this->endRow = endRow;
    this->endCol = endCol;
}

bool Move::prepare(const ChessBoard& board) {
    if (!board.isInsideBoard(startRow, startCol) ||
        !board.isInsideBoard(endRow, endCol)) {
        return false;
    }

    Piece* moving = board.getPiece(startRow, startCol);
    if (moving == nullptr) {
        return false;
    }

    movingType = moving->getType();
    movingWasWhite = moving->getColor();
    movingHadMovedBefore = moving->hasMoved();

    isCapture = false;
    isEnPassant = false;
    isCastling = false;
    isKingsideCastle = false;
    capturedRow = -1;
    capturedCol = -1;
    capturedType = NONE;
    capturedWasWhite = true;
    capturedHadMoved = false;
    rookStartRow = -1;
    rookStartCol = -1;
    rookEndRow = -1;
    rookEndCol = -1;
    rookHadMovedBefore = false;

    previousEnPassantRow = board.getEnPassantRow();
    previousEnPassantCol = board.getEnPassantCol();
    newEnPassantRow = -1;
    newEnPassantCol = -1;

    // Normal capture or en-passant capture.
    Piece* destination = board.getPiece(endRow, endCol);
    if (destination != nullptr) {
        if (destination->getColor() == movingWasWhite) {
            return false;
        }
        isCapture = true;
        capturedRow = endRow;
        capturedCol = endCol;
        capturedType = destination->getType();
        capturedWasWhite = destination->getColor();
        capturedHadMoved = destination->hasMoved();
    } else if (movingType == PAWN &&
               startCol != endCol &&
               board.getEnPassantRow() == endRow &&
               board.getEnPassantCol() == endCol) {
        Piece* capturedPawn = board.getPiece(startRow, endCol);
        if (capturedPawn == nullptr || capturedPawn->getType() != PAWN ||
            capturedPawn->getColor() == movingWasWhite) {
            return false;
        }
        isCapture = true;
        isEnPassant = true;
        capturedRow = startRow;
        capturedCol = endCol;
        capturedType = PAWN;
        capturedWasWhite = capturedPawn->getColor();
        capturedHadMoved = capturedPawn->hasMoved();
    }

    // Castling metadata.
    if (movingType == KING &&
        startRow == endRow && endCol - startCol == 2) {
        isCastling = true;
        isKingsideCastle = true;
        rookStartRow = startRow;
        rookStartCol = 7;
        rookEndRow = startRow;
        rookEndCol = 5;
    } else if (movingType == KING &&
               startRow == endRow && startCol - endCol == 2) {
        isCastling = true;
        isKingsideCastle = false;
        rookStartRow = startRow;
        rookStartCol = 0;
        rookEndRow = startRow;
        rookEndCol = 3;
    }

    if (isCastling) {
        Piece* rook = board.getPiece(rookStartRow, rookStartCol);
        if (rook == nullptr || rook->getType() != ROOK ||
            rook->getColor() != movingWasWhite || rook->hasMoved()) {
            return false;
        }
        rookHadMovedBefore = rook->hasMoved();
    }

    // A two-square pawn advance creates an en-passant target.
    int rowDiff = endRow - startRow;
    if (rowDiff < 0) {
        rowDiff = -rowDiff;
    }
    if (movingType == PAWN && rowDiff == 2) {
        newEnPassantRow = (startRow + endRow) / 2;
        newEnPassantCol = startCol;
    }

    // Promotion is compulsory when a pawn reaches the last rank.
    bool pawnOnLastRank = movingType == PAWN &&
                          (endRow == 0 || endRow == 7);
    if (pawnOnLastRank) {
        if (promotionType == NONE ||
            promotionType == KING ||
            promotionType == PAWN) {
            promotionType = QUEEN;
        }
    } else {
        promotionType = NONE;
    }

    prepared = true;
    return true;
}

bool Move::execute(ChessBoard& board) {
    if (!prepared && !prepare(board)) {
        return false;
    }
    if (board.getPiece(startRow, startCol) == nullptr) {
        return false;
    }
    if (isCastling && board.getPiece(rookStartRow, rookStartCol) == nullptr) {
        return false;
    }
    if (isCapture && board.getPiece(capturedRow, capturedCol) == nullptr) {
        return false;
    }

    // Remove the captured piece first, wherever it actually is.
    if (isCapture) {
        board.removePiece(capturedRow, capturedCol);
    }

    if (promotionType != NONE) {
        board.removePiece(startRow, startCol);
        Piece* promoted = createPiece(promotionType, movingWasWhite);
        promoted->setMoved(true);
        board.placePiece(endRow, endCol, promoted);
    } else {
        Piece* moving = board.releasePiece(startRow, startCol);
        if (moving == nullptr) {
            return false;
        }
        moving->setMoved(true);
        board.placePiece(endRow, endCol, moving);
    }

    if (isCastling) {
        Piece* rook = board.releasePiece(rookStartRow, rookStartCol);
        if (rook == nullptr) {
            return false;
        }
        rook->setMoved(true);
        board.placePiece(rookEndRow, rookEndCol, rook);
    }

    board.setEnPassant(newEnPassantRow, newEnPassantCol);
    return true;
}

bool Move::undo(ChessBoard& board) {
    if (!prepared) {
        return false;
    }

    if (isCastling) {
        Piece* king = board.releasePiece(endRow, endCol);
        if (king == nullptr) {
            return false;
        }
        king->setMoved(movingHadMovedBefore);
        board.placePiece(startRow, startCol, king);

        Piece* rook = board.releasePiece(rookEndRow, rookEndCol);
        if (rook == nullptr) {
            return false;
        }
        rook->setMoved(rookHadMovedBefore);
        board.placePiece(rookStartRow, rookStartCol, rook);
    } else if (promotionType != NONE) {
        board.removePiece(endRow, endCol);

        Piece* pawn = createPiece(PAWN, movingWasWhite);
        pawn->setMoved(movingHadMovedBefore);
        board.placePiece(startRow, startCol, pawn);

        if (isCapture) {
            Piece* captured = createPiece(capturedType, capturedWasWhite);
            captured->setMoved(capturedHadMoved);
            board.placePiece(capturedRow, capturedCol, captured);
        }
    } else {
        Piece* moving = board.releasePiece(endRow, endCol);
        if (moving == nullptr) {
            return false;
        }
        moving->setMoved(movingHadMovedBefore);
        board.placePiece(startRow, startCol, moving);

        if (isCapture) {
            Piece* captured = createPiece(capturedType, capturedWasWhite);
            captured->setMoved(capturedHadMoved);
            board.placePiece(capturedRow, capturedCol, captured);
        }
    }

    board.setEnPassant(previousEnPassantRow, previousEnPassantCol);
    return true;
}

bool Move::isPromotion() const {
    return promotionType != NONE;
}
