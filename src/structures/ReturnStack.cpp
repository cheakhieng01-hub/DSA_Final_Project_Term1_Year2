#include "structures/ReturnStack.h"

ReturnStack::ReturnStack() {}

ReturnStack::~ReturnStack() {
    // TODO(PHANEA, W9): free all nodes
}

void ReturnStack::push(const ReturnEntry& entry) {
    (void)entry;
}

bool ReturnStack::pop(ReturnEntry& out) {
    (void)out;
    return false;
}

bool ReturnStack::peek(ReturnEntry& out) const {
    (void)out;
    return false;
}

bool ReturnStack::isEmpty() const {
    return top == nullptr;
}

int ReturnStack::size() const {
    return count;
}

void ReturnStack::display(int limit) const {
    (void)limit;
}
