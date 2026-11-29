#ifndef MOVEHISTORY_H
#define MOVEHISTORY_H

#include <string>

using namespace std;

// A small copy of one history entry for the GUI.
struct HistoryEntry {
    string notation;
    bool isWhite;
};

// Singly linked list of completed moves.
class MoveHistory {
private:
    struct MoveNode {
        int startRow;
        int startCol;
        int endRow;
        int endCol;
        char pieceSymbol;
        bool isWhite;
        string notation;
        MoveNode* next;
    };

    MoveNode* head;
    MoveNode* tail;
    int totalMoves;

public:
    MoveHistory();
    ~MoveHistory();

    void addMove(int startRow, int startCol,
                 int endRow, int endCol,
                 char pieceSymbol, bool isWhite,
                 string notation);
    bool removeLast();
    void cleanHistory();

    bool isEmpty() const;
    int getTotalMoves() const;

    // Copies the most recent entries into out[], oldest first.
    // Returns the number of entries written (at most max).
    int getRecentEntries(HistoryEntry out[], int max) const;
};

#endif
