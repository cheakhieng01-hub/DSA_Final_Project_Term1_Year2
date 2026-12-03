#include "structures/BorrowList.h"

BorrowList::BorrowList() {}

BorrowList::~BorrowList() {
    // TODO(PHANEA, W9): free all nodes
}

std::string BorrowList::generateBorrowId() {
    return "";
}

void BorrowList::addRecord(const BorrowRecord& record) {
    (void)record;
}

BorrowNode* BorrowList::findById(const std::string& borrowId) const {
    (void)borrowId;
    return nullptr;
}

BorrowNode* BorrowList::findActive(const std::string& studentId, const std::string& isbn) const {
    (void)studentId;
    (void)isbn;
    return nullptr;
}

bool BorrowList::hasActiveForBook(const std::string& isbn) const {
    (void)isbn;
    return false;
}

bool BorrowList::hasActiveForStudent(const std::string& studentId) const {
    (void)studentId;
    return false;
}

void BorrowList::displayAll() const {}

void BorrowList::displayActive() const {}

BorrowNode* BorrowList::getHead() const {
    return head;
}

void BorrowList::setHead(BorrowNode* h) {
    head = h;
}

int BorrowList::size() const {
    return count;
}

void BorrowList::setSize(int n) {
    count = n;
}

void BorrowList::setNextNumber(int n) {
    nextNumber = n;
}
