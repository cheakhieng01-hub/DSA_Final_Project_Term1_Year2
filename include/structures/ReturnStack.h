#pragma once

#include "models/ReturnEntry.h"

struct ReturnNode {
    ReturnEntry data;
    ReturnNode* next = nullptr;
};

class ReturnStack {
private:
    ReturnNode* top = nullptr;
    int count = 0;

public:
    ReturnStack();
    ~ReturnStack();

    void push(const ReturnEntry& entry);
    bool pop(ReturnEntry& out);
    bool peek(ReturnEntry& out) const;
    bool isEmpty() const;
    int size() const;
    const ReturnNode* getTop() const { return top; }
    void display(int limit = 5) const;
};
