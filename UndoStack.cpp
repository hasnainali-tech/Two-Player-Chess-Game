#include "UndoStack.h"

UndoStack::UndoStack() {
    top = nullptr;
    count = 0;
}

UndoStack::~UndoStack() {
    clear();
}

void UndoStack::push(Move move) {
    Node* node = new Node;
    node->move = move;
    node->next = top;
    top = node;
    count++;
}

bool UndoStack::pop(Move& out) {
    if (top == nullptr) {
        return false;
    }
    Node* oldTop = top;
    top = top->next;
    out = oldTop->move;
    delete oldTop;
    count--;
    return true;
}

bool UndoStack::isEmpty() const {
    return top == nullptr;
}

int UndoStack::size() const {
    return count;
}

void UndoStack::clear() {
    while (top != nullptr) {
        Node* next = top->next;
        delete top;
        top = next;
    }
    count = 0;
}
