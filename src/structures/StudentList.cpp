#include "structures/StudentList.h"
#include "structures/BorrowList.h"

StudentList::StudentList() {}

StudentList::~StudentList() {
    // TODO(PHANEA, W9): free all nodes
}

bool StudentList::addStudent(const Student& student) {
    (void)student;
    return false;
}

StudentNode* StudentList::findById(const std::string& studentId) const {
    (void)studentId;
    return nullptr;
}

bool StudentList::updateStudent(const Student& student) {
    (void)student;
    return false;
}

bool StudentList::removeStudent(const std::string& studentId, const BorrowList& borrows) {
    (void)studentId;
    (void)borrows;
    return false;
}

void StudentList::displayAll() const {}

StudentNode* StudentList::getHead() const {
    return head;
}

void StudentList::setHead(StudentNode* h) {
    head = h;
}

int StudentList::size() const {
    return count;
}

void StudentList::setSize(int n) {
    count = n;
}
