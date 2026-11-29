#include "MoveHistory.h"

MoveHistory::MoveHistory() {
    head = nullptr;
    tail = nullptr;
    totalMoves = 0;
}

MoveHistory::~MoveHistory() {
    cleanHistory();
}

void MoveHistory::addMove(int startRow, int startCol,
                          int endRow, int endCol,
                          char pieceSymbol, bool isWhite,
                          string notation) {
    MoveNode* node = new MoveNode;
    node->startRow = startRow;
    node->startCol = startCol;
    node->endRow = endRow;
    node->endCol = endCol;
    node->pieceSymbol = pieceSymbol;
    node->isWhite = isWhite;
    node->notation = notation;
    node->next = nullptr;

    if (head == nullptr) {
        head = node;
        tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    totalMoves++;
}

bool MoveHistory::removeLast() {
    if (head == nullptr) {
        return false;
    }
    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
        totalMoves = 0;
        return true;
    }

    MoveNode* previous = head;
    while (previous->next != tail) {
        previous = previous->next;
    }
    delete tail;
    tail = previous;
    tail->next = nullptr;
    totalMoves--;
    return true;
}

void MoveHistory::cleanHistory() {
    MoveNode* current = head;
    while (current != nullptr) {
        MoveNode* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
    totalMoves = 0;
}

bool MoveHistory::isEmpty() const {
    return head == nullptr;
}

int MoveHistory::getTotalMoves() const {
    return totalMoves;
}

int MoveHistory::getRecentEntries(HistoryEntry out[], int max) const {
    if (out == nullptr || max <= 0 || head == nullptr) {
        return 0;
    }

    // Skip the oldest entries so the last max entries remain.
    int skip = 0;
    if (totalMoves > max) {
        skip = totalMoves - max;
    }

    MoveNode* current = head;
    for (int i = 0; i < skip && current != nullptr; i++) {
        current = current->next;
    }

    int count = 0;
    while (current != nullptr && count < max) {
        out[count].notation = current->notation;
        out[count].isWhite = current->isWhite;
        count++;
        current = current->next;
    }
    return count;
}
