#ifndef KNIGHT_H
#define KNIGHT_H

#include "Piece.h"

class Knight : public Piece {
public:
    Knight(bool white);

    PieceType getType() const;
    Piece* clone() const;
    bool isValidMove(int startRow, int startCol,
                     int endRow, int endCol,
                     const ChessBoard& board) const;
};

#endif
