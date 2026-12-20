#include <iomanip>
#include <iostream>
#include "structures/BorrowList.h"

BorrowList::BorrowList() {}

BorrowList::~BorrowList() {
    // TODO(PHANEA, W9): free all nodes
    BorrowNode* current = head;
    while (current != nullptr) {
        BorrowNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    count = 0;
}

std::string BorrowList::generateBorrowId() {
    std::string numStr = std::to_string(nextNumber);
    while (numStr.length() < 4)
    {
        numStr = "0" + numStr;
    }
    nextNumber += 1;
    return "B" + numStr;
}

void BorrowList::addRecord(const BorrowRecord& record) {
    BorrowNode* newNode = new BorrowNode;
    newNode->data = record;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
    } else {
        BorrowNode* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
    count++;
}

BorrowNode* BorrowList::findById(const std::string& borrowId) const {
    BorrowNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.borrowId == borrowId) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

BorrowNode* BorrowList::findActive(const std::string& studentId, const std::string& isbn) const {
    BorrowNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.studentId == studentId &&
            curr->data.isbn == isbn &&
            curr->data.status == "Borrowed") {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool BorrowList::hasActiveForBook(const std::string& isbn) const {
    BorrowNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.isbn == isbn && curr->data.status == "Borrowed") {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool BorrowList::hasActiveForStudent(const std::string& studentId) const {
    BorrowNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.studentId == studentId && curr->data.status == "Borrowed") {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

void BorrowList::displayAll() const {
    if (head == nullptr) {
        std::cout << "No borrow records found.\n";
        return;
    }

    std::cout << std::left
              << std::setw(10) << "BorrowID"
              << std::setw(12) << "StudentID"
              << std::setw(16) << "ISBN"
              << std::setw(13) << "BorrowDate"
              << std::setw(13) << "ReturnDate"
              << "Status\n";

    BorrowNode* curr = head;
    while (curr != nullptr) {
        std::cout << std::left
                  << std::setw(10) << curr->data.borrowId
                  << std::setw(12) << curr->data.studentId
                  << std::setw(16) << curr->data.isbn
                  << std::setw(13) << curr->data.borrowDate
                  << std::setw(13) << (curr->data.returnDate.empty() ? "-" : curr->data.returnDate)
                  << curr->data.status << '\n';
        curr = curr->next;
    }
}

void BorrowList::displayActive() const {
    bool found = false;
    BorrowNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.status == "Borrowed") {
            if (!found) {
                std::cout << std::left
                          << std::setw(10) << "BorrowID"
                          << std::setw(12) << "StudentID"
                          << std::setw(16) << "ISBN"
                          << std::setw(13) << "BorrowDate"
                          << "Status\n";
                found = true;
            }
            std::cout << std::left
                      << std::setw(10) << curr->data.borrowId
                      << std::setw(12) << curr->data.studentId
                      << std::setw(16) << curr->data.isbn
                      << std::setw(13) << curr->data.borrowDate
                      << curr->data.status << '\n';
        }
        curr = curr->next;
    }

    if (!found) {
        std::cout << "No active borrow records found.\n";
    }
}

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
