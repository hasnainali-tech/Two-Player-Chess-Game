#ifndef GAME_H
#define GAME_H

#include "ChessBoard.h"
#include "Player.h"
#include "MoveHistory.h"
#include "UndoStack.h"
#include "ScoreBST.h"
#include "HashTable.h"
#include "Sorting.h"
#include <string>

using namespace std;

class Game {
private:
    ChessBoard board;
    Player whitePlayer;
    Player blackPlayer;
    Player* currentPlayer;

    MoveHistory history;
    UndoStack undoStack;
    ScoreBST scoreTree;
    HashTable positionTable;

    int halfmoveClock;
    int fullmoveNumber;
    bool gameOver;
    string gameResult;
    string lastMessage;

    void resetGame();
    void notify(string message);
    string squareName(int row, int col) const;
    string buildNotation(Move move, bool check, bool checkmate) const;
    string describeInvalidMove(Piece* piece, int startRow, int startCol,
                               int endRow, int endCol) const;
    char pieceTypeLetter(PieceType type) const;
    PieceType promotionFromChar(char c) const;
    void endGame(bool whiteWins, bool draw, string reason);
    void recordPosition();

public:
    Game();

    // Read-only information used by the GUI.
    ChessBoard* getBoard();
    Player getWhitePlayer() const;
    Player getBlackPlayer() const;
    Player getCurrentPlayer() const;
    MoveHistory* getHistory();

    bool isGameOver() const;
    string getGameResult() const;
    int getFullmoveNumber() const;
    int getHalfmoveClock() const;
    int getCurrentRepetitionCount() const;
    int getScoreRecordCount() const;
    string getCastlingRights() const;
    bool isCurrentPlayerInCheck() const;

    // Game actions.
    bool isLegalMove(int startRow, int startCol,
                     int endRow, int endCol) const;
    bool tryMove(int startRow, int startCol,
                 int endRow, int endCol, char promotionChar);
    void undoLastMove();
    bool canUndo() const;
    void restartGame();
    void startNewGame(string whiteName, string blackName);

    string getLastMessage() const;
    void clearLastMessage();

    int getScoreRecords(ScoreRecord out[], int max) const;
    int buildLeaderboard(LeaderboardEntry out[], int max) const;

    // Chess rule helpers.
    bool isInCheck(const ChessBoard& board, bool white) const;
    bool hasAnyLegalMove(const ChessBoard& board, bool white) const;
    bool isCheckmate(const ChessBoard& board, bool white) const;
    bool isStalemate(const ChessBoard& board, bool white) const;
    bool isInsufficientMaterial(const ChessBoard& board) const;
    bool isFiftyMoveDraw(int clock) const;
    bool wouldLeaveKingInCheck(const ChessBoard& board,
                               Move move, bool movingWhite) const;
};

#endif
