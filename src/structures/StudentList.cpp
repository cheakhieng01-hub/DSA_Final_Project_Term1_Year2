#include "structures/StudentList.h"
#include "structures/BorrowList.h"
#include "services/Validation.h"
#include <iostream>

StudentList::StudentList() {}

StudentList::~StudentList() {
    // TODO(PHANEA, W9): free all nodes
      StudentNode* current = head;

    while (current != nullptr) {

        StudentNode* temp = current;

        current = current->next;

        delete temp;
    }

    head = nullptr;
    count = 0;
}

bool StudentList::addStudent(const Student& student) {
    //(void)student;
       if (isBlank(student.studentId) ||
        isBlank(student.fullName) ||
        isBlank(student.major)) {
        return false;
    }
    std::string id = trim(student.studentId);
    std::string name = trim(student.fullName);
    std::string major = trim(student.major);
    if (findById(id) != nullptr) {
        return false;
    }
     StudentNode* newNode = new StudentNode;
     newNode->data.studentId = id;
     newNode->data.fullName = name;
     newNode->data.major = major;
     newNode->next = head;
     head = newNode;
     count++;

    return true;
  
    
    
}

StudentNode* StudentList::findById(const std::string& studentId) const {
    //(void)studentId;
    StudentNode* current = head;

while (current != nullptr) {
    if (current->data.studentId == studentId) {
        return current;
    } else {
        current = current->next;
    }
}
     return nullptr;
}

bool StudentList::updateStudent(const Student& student) {
    //(void)student;
       if (isBlank(student.studentId) ||
        isBlank(student.fullName) ||
        isBlank(student.major)) {
        return false;
    }
    std::string id = trim(student.studentId);
    StudentNode* current = findById(id);
     if (current == nullptr) {
        return false;
    }
     current->data.fullName = trim(student.fullName);
     current->data.major = trim(student.major);
     return true;

}

bool StudentList::removeStudent(const std::string& studentId, const BorrowList& borrows) {
    //(void)studentId;
    //(void)borrows;

    StudentNode* current = findById(studentId);

    if (current == nullptr) {
        return false;
    }

    //  Check active borrow records
    if (borrows.hasActiveForStudent(studentId)) {
        return false;
    }

    //Create previous pointer
    StudentNode* previous = nullptr;
    current = head;

    //Find student node
    while (current != nullptr) {

        if (current->data.studentId == studentId) {

            //Remove node
            if (previous == nullptr) {
                head = current->next;
            } else {
                previous->next = current->next;
            }

            delete current;
            count--;

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;

}

void StudentList::displayAll() const {
     if (head == nullptr) {
        std::cout << "No students found.\n";
        return;
    }

    StudentNode* current = head;

    std::cout << "\n========== STUDENT LIST ==========\n";
    std::cout << "Student ID\tFull Name\tMajor\n";
    std::cout << "----------------------------------------\n";

    while (current != nullptr) {

        std::cout << current->data.studentId << "\t\t";
        std::cout << current->data.fullName << "\t\t";
        std::cout << current->data.major << std::endl;

        current = current->next;
    }

    std::cout << "\nTotal Students: " << count << std::endl;

}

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


