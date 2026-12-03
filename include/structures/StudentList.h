#pragma once

#include <string>
#include "models/Student.h"

class BorrowList;

struct StudentNode {
    Student data;
    StudentNode* next = nullptr;
};

class StudentList {
private:
    StudentNode* head = nullptr;
    int count = 0;

public:
    StudentList();
    ~StudentList();

    // TODO(PHANEA, W4): validate, reject duplicate Student ID, then insert
    bool addStudent(const Student& student);

    // TODO(PHANEA, W4): nullptr if not found
    StudentNode* findById(const std::string& studentId) const;

    // TODO(PHANEA, W4)
    bool updateStudent(const Student& student);

    // TODO(PHANEA, W4): remove only if no active borrow records exist
    bool removeStudent(const std::string& studentId, const BorrowList& borrows);

    // TODO(PHANEA, W4): print all students in a formatted table
    void displayAll() const;

    StudentNode* getHead() const;
    void setHead(StudentNode* h);
    int size() const;
    void setSize(int n);
};
