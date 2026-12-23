#pragma once

#include <string>
#include "models/BorrowRecord.h"

struct BorrowNode {
    BorrowRecord data;
    BorrowNode* next = nullptr;
};

class BorrowList {
private:
    BorrowNode* head = nullptr;
    int count = 0;
    int nextNumber = 1;

public:
    BorrowList();
    ~BorrowList();

    std::string generateBorrowId();
    void addRecord(const BorrowRecord& record);
    BorrowNode* findById(const std::string& borrowId) const;
    BorrowNode* findActive(const std::string& studentId, const std::string& isbn) const;
    bool hasActiveForBook(const std::string& isbn) const;
    bool hasActiveForStudent(const std::string& studentId) const;
    void displayAll() const;
    void displayActive() const;

    BorrowNode* getHead() const;
    void setHead(BorrowNode* h);
    int size() const;
    void setSize(int n);
    void setNextNumber(int n);
};
