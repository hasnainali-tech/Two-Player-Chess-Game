#include "ChessPuzzle.h"

PuzzleSolution::PuzzleSolution() {
    size = 0;
    solutionCount = 0;
    recursiveCalls = 0;
    hasSolution = false;
    for (int i = 0; i < 8; i++) {
        queenCol[i] = -1;
    }
}

ChessPuzzle::ChessPuzzle() {
    boardSize = 0;
    hasFirstSolution = false;
    solutionCount = 0;
    recursiveCalls = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        queenCol[i] = -1;
        firstSolution[i] = -1;
    }
}

PuzzleSolution ChessPuzzle::solvePuzzle(int n) {
    PuzzleSolution result;

    if (n < 4 || n > MAX_SIZE) {
        n = MAX_SIZE;
    }

    boardSize = n;
    solutionCount = 0;
    recursiveCalls = 0;
    hasFirstSolution = false;
    for (int i = 0; i < MAX_SIZE; i++) {
        queenCol[i] = -1;
        firstSolution[i] = -1;
    }

    solve(0);

    result.size = n;
    result.solutionCount = solutionCount;
    result.recursiveCalls = recursiveCalls;
    result.hasSolution = hasFirstSolution;
    if (hasFirstSolution) {
        for (int i = 0; i < n; i++) {
            result.queenCol[i] = firstSolution[i];
        }
    }
    return result;
}

bool ChessPuzzle::isSafe(int row, int col) const {
    for (int previousRow = 0; previousRow < row; previousRow++) {
        int previousCol = queenCol[previousRow];
        int rowDistance = row - previousRow;
        int colDistance = previousCol - col;
        if (colDistance < 0) {
            colDistance = -colDistance;
        }
        if (previousCol == col || colDistance == rowDistance) {
            return false;
        }
    }
    return true;
}

void ChessPuzzle::solve(int row) {
    recursiveCalls++;

    // Base case: every row has a queen, so this is a complete solution.
    if (row == boardSize) {
        solutionCount++;
        if (!hasFirstSolution) {
            hasFirstSolution = true;
            for (int i = 0; i < boardSize; i++) {
                firstSolution[i] = queenCol[i];
            }
        }
        return;
    }

    // Try every column in this row. If the placement is safe, recurse to
    // the next row. After returning, the queen is removed (backtracking).
    for (int col = 0; col < boardSize; col++) {
        if (isSafe(row, col)) {
            queenCol[row] = col;
            solve(row + 1);
            queenCol[row] = -1;
        }
    }
}
