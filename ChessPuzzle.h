#ifndef CHESSPUZZLE_H
#define CHESSPUZZLE_H

// Result of the recursive N-Queens solver. The GUI displays this result.
struct PuzzleSolution {
    int size;
    int solutionCount;
    int recursiveCalls;
    bool hasSolution;
    int queenCol[8];       // queenCol[row] = column of the queen

    PuzzleSolution();
};

// N-Queens puzzle. The solver uses recursion and backtracking.
class ChessPuzzle {
private:
    static const int MAX_SIZE = 8;

    int boardSize;
    int queenCol[MAX_SIZE];       // queenCol[row] = column of queen in that row
    int firstSolution[MAX_SIZE];
    bool hasFirstSolution;
    int solutionCount;
    int recursiveCalls;

    bool isSafe(int row, int col) const;
    void solve(int row);

public:
    ChessPuzzle();

    // Runs the recursive solver and returns its result.
    PuzzleSolution solvePuzzle(int n);
};

#endif
