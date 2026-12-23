#pragma once

#include <string>
#include <vector>
#include "structures/BookList.h"
#include "structures/StudentList.h"
#include "structures/BorrowList.h"

std::vector<std::string> splitCSV(const std::string& line);

bool loadBooks(BookList& books, const std::string& path);
bool loadStudents(StudentList& students, const std::string& path);
bool loadBorrows(BorrowList& borrows, const std::string& path);
bool loadReservations(BookList& books, const std::string& path);

bool saveBooks(const BookList& books, const std::string& path);
bool saveStudents(const StudentList& students, const std::string& path);
bool saveBorrows(const BorrowList& borrows, const std::string& path);
bool saveReservations(const BookList& books, const std::string& path);
