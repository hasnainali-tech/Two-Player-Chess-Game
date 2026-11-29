#ifndef MOVE_H
#define MOVE_H

#include "Piece.h"
#include <string>

using namespace std;

class ChessBoard;

// One complete move, including enough information to reverse it.
class Move {
public:
    int startRow;
    int startCol;
    int endRow;
    int endCol;

    PieceType movingType;
    bool movingWasWhite;

    bool isCapture;
    bool isEnPassant;
    bool isCastling;
    bool isKingsideCastle;
    PieceType promotionType;

    int capturedRow;
    int capturedCol;
    PieceType capturedType;
    bool capturedWasWhite;
    bool capturedHadMoved;

    int rookStartRow;
    int rookStartCol;
    int rookEndRow;
    int rookEndCol;

    bool movingHadMovedBefore;
    bool rookHadMovedBefore;

    int previousEnPassantRow;
    int previousEnPassantCol;
    int newEnPassantRow;
    int newEnPassantCol;

    int previousHalfmoveClock;

    string notation;

    Move();
    Move(int startRow, int startCol, int endRow, int endCol);

    // Reads the board and fills in the flags. Does not modify the board.
    bool prepare(const ChessBoard& board);

    // Applies the move to the board. The captured piece is deleted; undo()
    // recreates it from the stored type and colour.
    bool execute(ChessBoard& board);

    // Reverses execute().
    bool undo(ChessBoard& board);

    bool isPromotion() const;

private:
    bool prepared;
};

#endif
