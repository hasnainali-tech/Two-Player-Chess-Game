#ifndef QUEEN_H
#define QUEEN_H

#include "Piece.h"

class Queen : public Piece {
public:
    Queen(bool white);

    PieceType getType() const;
    Piece* clone() const;
    bool isValidMove(int startRow, int startCol,
                     int endRow, int endCol,
                     const ChessBoard& board) const;
};

#endif
