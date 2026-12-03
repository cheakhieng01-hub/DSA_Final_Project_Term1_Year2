#include "services/FileIO.h"

std::vector<std::string> splitCSV(const std::string& line) {
    (void)line;
    return {};
}

bool loadBooks(BookList& books, const std::string& path) {
    (void)books;
    (void)path;
    return false;
}

bool loadStudents(StudentList& students, const std::string& path) {
    (void)students;
    (void)path;
    return false;
}

bool loadBorrows(BorrowList& borrows, const std::string& path) {
    (void)borrows;
    (void)path;
    return false;
}

bool loadReservations(BookList& books, const std::string& path) {
    (void)books;
    (void)path;
    return false;
}

bool saveBooks(const BookList& books, const std::string& path) {
    (void)books;
    (void)path;
    return false;
}

bool saveStudents(const StudentList& students, const std::string& path) {
    (void)students;
    (void)path;
    return false;
}

bool saveBorrows(const BorrowList& borrows, const std::string& path) {
    (void)borrows;
    (void)path;
    return false;
}

bool saveReservations(const BookList& books, const std::string& path) {
    (void)books;
    (void)path;
    return false;
}
