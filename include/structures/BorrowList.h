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

    // TODO(KEN, W5): make "B0001", "B0002", ... (must be unique)
    std::string generateBorrowId();

    // TODO(KEN, W5): append a new record at the end of the list
    void addRecord(const BorrowRecord& record);

    // TODO(KEN, W5): nullptr if not found
    BorrowNode* findById(const std::string& borrowId) const;

    // TODO(KEN, W5): find active ("Borrowed") record for student + ISBN
    BorrowNode* findActive(const std::string& studentId, const std::string& isbn) const;

    // TODO(KEN, W5): check active borrows for BookList / StudentList removal
    bool hasActiveForBook(const std::string& isbn) const;
    bool hasActiveForStudent(const std::string& studentId) const;

    // TODO(KEN, W5): print all records / only active ones
    void displayAll() const;
    void displayActive() const;

    BorrowNode* getHead() const;
    void setHead(BorrowNode* h);
    int size() const;
    void setSize(int n);
    void setNextNumber(int n);
};
