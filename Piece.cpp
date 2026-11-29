#include "Piece.h"
#include "King.h"
#include "Queen.h"
#include "Rook.h"
#include "Bishop.h"
#include "Knight.h"
#include "Pawn.h"

Piece::Piece(char symbol, bool white) {
    this->symbol = symbol;
    this->white = white;
    moved = false;
}

Piece::~Piece() {
}

char Piece::getSymbol() const {
    return symbol;
}

bool Piece::getColor() const {
    return white;
}

bool Piece::hasMoved() const {
    return moved;
}

void Piece::setMoved(bool value) {
    moved = value;
}

void Piece::markMoved() {
    moved = true;
}

Piece* createPiece(PieceType type, bool white) {
    if (type == KING) {
        return new King(white);
    }
    if (type == QUEEN) {
        return new Queen(white);
    }
    if (type == ROOK) {
        return new Rook(white);
    }
    if (type == BISHOP) {
        return new Bishop(white);
    }
    if (type == KNIGHT) {
        return new Knight(white);
    }
    if (type == PAWN) {
        return new Pawn(white);
    }
    return nullptr;
}
