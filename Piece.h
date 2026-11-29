#ifndef PIECE_H
#define PIECE_H

class ChessBoard;

// The six piece types plus NONE (used by Move when there is no promotion).
enum PieceType {
    KING,
    QUEEN,
    ROOK,
    BISHOP,
    KNIGHT,
    PAWN,
    NONE
};

// Base class for every chess piece. The board owns the real pieces.
// clone() creates a copy, which is used when the board is copied for
// checking whether a move would leave the king in check.
class Piece {
protected:
    char symbol;       // Uppercase = White, lowercase = Black
    bool white;        // true for White
    bool moved;        // has this piece moved from its starting square?

public:
    Piece(char symbol, bool white);
    virtual ~Piece();

    char getSymbol() const;
    bool getColor() const;          // true = White
    bool hasMoved() const;
    void setMoved(bool value);
    void markMoved();

    virtual PieceType getType() const = 0;
    virtual Piece* clone() const = 0;

    // Pseudo-legal movement only. King safety and turn order are handled
    // by Game.
    virtual bool isValidMove(int startRow, int startCol,
                             int endRow, int endCol,
                             const ChessBoard& board) const = 0;
};

// Creates a new piece. The caller becomes responsible for deleting it.
Piece* createPiece(PieceType type, bool white);

#endif
