#ifndef CHESSGUI_H
#define CHESSGUI_H

#include "ChessPuzzle.h"
#include "Game.h"
#include "KnightGraph.h"
#include "MoveHistory.h"
#include "Sorting.h"
#include "raylib.h"
#include <string>

using namespace std;

// All drawing and mouse handling lives here. The class never decides
// whether a chess move is legal; it asks Game instead.
class ChessGUI {
private:
    Game& game;
    Texture2D pieceTextures[12];

    int selectedRow;
    int selectedCol;
    bool legalMoves[8][8];

    int lastMoveFromRow;
    int lastMoveFromCol;
    int lastMoveToRow;
    int lastMoveToCol;

    bool promotionActive;
    int promotionFromRow;
    int promotionFromCol;
    int promotionToRow;
    int promotionToCol;

    bool scoresOpen;
    SortAlgorithm scoresAlgorithm;
    LeaderboardEntry leaderboard[64];
    int leaderboardCount;
    ScoreRecord scoreRecords[256];
    int scoreRecordCount;

    bool puzzleOpen;
    ChessPuzzle puzzle;
    PuzzleSolution puzzleSolution;
    int puzzleSize;

    bool knightGraphOpen;
    KnightGraph knightGraph;
    KnightBfsResult knightBfs;
    int knightStartRow;
    int knightStartCol;

    string uiMessage;
    bool exitRequested;

    void loadTextures();
    void unloadTextures();
    const Texture2D* textureForPiece(char symbol) const;
    void drawPieceTexture(char symbol, Rectangle destination) const;
    void drawPiece(char symbol, int row, int col) const;

    void updateInput();
    void handleBoardClick(int row, int col);
    void selectSquare(int row, int col);
    void clearSelection();
    void updateLegalMoves();

    void restartGame();
    void undoMove();
    void openScores();
    void openPuzzle();
    void openKnightGraph();
    void runKnightBfs(int row, int col);
    void applyScoreSort(SortAlgorithm algorithm);
    void applyPromotion(char piece);

    void draw() const;
    void drawBoard() const;
    void drawPanel() const;
    void drawPlayerRow(Player player, int y, bool active) const;
    void drawPromotionOverlay() const;
    void drawScoresOverlay() const;
    void drawPuzzleOverlay() const;
    void drawKnightGraphOverlay() const;

    void drawButton(Rectangle rect, const char* label, bool enabled,
                    Color baseColor) const;

    bool boardSquareAt(Vector2 mouse, int& row, int& col) const;
    Rectangle squareRectangle(int row, int col) const;
    bool knightGraphSquareAt(Vector2 mouse, int& row, int& col) const;
    Rectangle knightGraphSquareRectangle(int row, int col) const;
    string statusText() const;

    Color lighten(Color color, int amount) const;
    void drawCenteredText(const char* text, int centerX, int y,
                          int fontSize, Color color) const;
    void drawWrappedText(string text, int x, int y, int maxWidth,
                         int fontSize, Color color, int maxLines) const;
    Rectangle promotionButtonRect(int index) const;
    Rectangle puzzleSizeButton(int index) const;
    Rectangle scoreSortButton(int index) const;

public:
    ChessGUI(Game& game);
    ~ChessGUI();

    void run();
};

#endif
