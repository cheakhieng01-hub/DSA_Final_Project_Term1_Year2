#pragma once

#include <string>
#include <vector>
#include "structures/BookList.h"
#include "structures/StudentList.h"
#include "structures/BorrowList.h"

// TODO(PHANEA, W5): split one CSV line into fields (handle quoted commas)
std::vector<std::string> splitCSV(const std::string& line);

// TODO(PHANEA, W5): load records from CSV (false if missing/unreadable)
bool loadBooks(BookList& books, const std::string& path);
bool loadStudents(StudentList& students, const std::string& path);
bool loadBorrows(BorrowList& borrows, const std::string& path);
bool loadReservations(BookList& books, const std::string& path);

// TODO(PHANEA, W5): save records to CSV (false if unwritable)
bool saveBooks(const BookList& books, const std::string& path);
bool saveStudents(const StudentList& students, const std::string& path);
bool saveBorrows(const BorrowList& borrows, const std::string& path);
bool saveReservations(const BookList& books, const std::string& path);
