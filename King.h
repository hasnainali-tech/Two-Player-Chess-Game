#ifndef KING_H
#define KING_H

#include "Piece.h"

class King : public Piece {
public:
    King(bool white);

    PieceType getType() const;
    Piece* clone() const;
    bool isValidMove(int startRow, int startCol,
                     int endRow, int endCol,
                     const ChessBoard& board) const;
};

#endif
