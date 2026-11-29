#ifndef ROOK_H
#define ROOK_H

#include "Piece.h"

class Rook : public Piece {
public:
    Rook(bool white);

    PieceType getType() const;
    Piece* clone() const;
    bool isValidMove(int startRow, int startCol,
                     int endRow, int endCol,
                     const ChessBoard& board) const;
};

#endif
