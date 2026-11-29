#ifndef UNDOSTACK_H
#define UNDOSTACK_H

#include "Move.h"

// Manual linked-list stack. No standard stack container is used.
class UndoStack {
private:
    struct Node {
        Move move;
        Node* next;
    };

    Node* top;
    int count;

public:
    UndoStack();
    ~UndoStack();

    void push(Move move);
    bool pop(Move& out);
    bool isEmpty() const;
    int size() const;
    void clear();
};

#endif
