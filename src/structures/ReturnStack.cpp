#include "structures/ReturnStack.h"
#include <iostream>
#include <iomanip>
#include <string>

ReturnStack::ReturnStack() {}

ReturnStack::~ReturnStack() {
    // TODO(PHANEA, W9): free all nodes
    ReturnNode* current = top;
    while (current != nullptr) {
        ReturnNode* temp = current;
        current = current->next;
        delete temp;
    }
    top = nullptr;
    count = 0;
}

// Put a new return on TOP of the stack.
void ReturnStack::push(const ReturnEntry& entry) {
    ReturnNode* node = new ReturnNode;
    node->data = entry;
    node->next = top;
    top = node;
    count++;
}

// Take the most recent return off the stack. False if the stack is empty.
bool ReturnStack::pop(ReturnEntry& out) {
    if (top == nullptr) return false;
    ReturnNode* node = top;
    out = node->data;
    top = top->next;
    delete node;
    count--;
    return true;
}

// Look at the most recent return without removing it.
bool ReturnStack::peek(ReturnEntry& out) const {
    if (top == nullptr) return false;
    out = top->data;
    return true;
}

bool ReturnStack::isEmpty() const {
    return top == nullptr;
}

int ReturnStack::size() const {
    return count;
}

// Print the last `limit` returns, newest first.
void ReturnStack::display(int limit) const {
    if (top == nullptr) { std::cout << "(no recent returns)" << std::endl; return; }
    if (limit <= 0) return;
    std::cout << std::left << std::setw(11) << "Borrow ID" << std::setw(15) << "ISBN"
              << std::setw(12) << "Student ID" << "Return Date" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    int shown = 0;
    for (ReturnNode* cur = top; cur != nullptr && shown < limit; cur = cur->next, shown++)
        std::cout << std::left << std::setw(11) << cur->data.borrowId
                  << std::setw(15) << cur->data.isbn
                  << std::setw(12) << cur->data.studentId
                  << cur->data.returnDate << std::endl;
}
