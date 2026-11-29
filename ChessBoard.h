#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include "Piece.h"
#include <string>

using namespace std;

// Owns all 64 squares. Row 0 is rank 8 (Black's back rank); row 7 is rank 1
// (White's back rank). Column 0 is the a-file.
class ChessBoard {
private:
    Piece* board[8][8];
    int enPassantRow;
    int enPassantCol;

public:
    ChessBoard();
    ChessBoard(const ChessBoard& other);
    ChessBoard& operator=(const ChessBoard& other);
    ~ChessBoard();

    // Board setup.
    void initializeBoard();
    void clearBoard();

    // Square access.
    Piece* getPiece(int row, int col) const;
    bool isInsideBoard(int row, int col) const;
    bool isEmpty(int row, int col) const;

    // The board owns pieces. releasePiece gives the piece to the caller.
    Piece* releasePiece(int row, int col);
    void placePiece(int row, int col, Piece* piece);
    void removePiece(int row, int col);

    // Movement helpers.
    bool isPathClear(int startRow, int startCol,
                     int endRow, int endCol) const;
    bool isValidMove(int startRow, int startCol,
                     int endRow, int endCol) const;
    bool movePiece(int startRow, int startCol,
                   int endRow, int endCol);

    // En-passant target square (-1, -1 when unavailable).
    int getEnPassantRow() const;
    int getEnPassantCol() const;
    void setEnPassant(int row, int col);
    void clearEnPassant();

    // Attack and king queries used by the rules.
    bool isSquareAttacked(int row, int col, bool byWhite) const;
    int findKingRow(bool white) const;
    int findKingCol(bool white) const;

    // Castling rights and a full position key used by the hash table.
    string castlingRights() const;
    string positionKey(bool whiteToMove) const;
};

#endif
