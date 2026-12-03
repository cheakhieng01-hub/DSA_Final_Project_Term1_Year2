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

    // TODO(KHEANG, W5): push on every successful return
    void push(const ReturnEntry& entry);

    // TODO(KHEANG, W5): pop most recent return, false if empty
    bool pop(ReturnEntry& out);

    // TODO(KHEANG, W5): inspect top without removing
    bool peek(ReturnEntry& out) const;

    bool isEmpty() const;
    int size() const;

    // TODO(KHEANG, W5): print last `limit` returns (newest first)
    void display(int limit = 5) const;
};
