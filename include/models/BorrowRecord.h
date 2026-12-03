#pragma once

#include <string>

struct BorrowRecord {
    std::string borrowId;
    std::string studentId;
    std::string isbn;
    std::string borrowDate;
    std::string returnDate;
    std::string status;
};
