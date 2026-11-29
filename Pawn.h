#ifndef PAWN_H
#define PAWN_H

#include "Piece.h"

class Pawn : public Piece {
public:
    Pawn(bool white);

    PieceType getType() const;
    Piece* clone() const;
    bool isValidMove(int startRow, int startCol,
                     int endRow, int endCol,
                     const ChessBoard& board) const;
};

#endif
