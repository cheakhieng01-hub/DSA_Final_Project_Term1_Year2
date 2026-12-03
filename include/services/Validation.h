#pragma once

#include <string>
#include "models/Book.h"

// TODO(KHEANG, W4): check ISBN format (digits, 10 or 13 characters)
bool isValidISBN(const std::string& isbn);

// TODO(KHEANG, W4): check all book fields and set errorMsg on failure
bool validateBook(const Book& book, std::string& errorMsg);

// TODO(PHANEA, W9): input guards and date/time helpers
std::string trim(const std::string& s);
bool isBlank(const std::string& s);
bool isNonNegativeInt(const std::string& s);
std::string todayDate();
std::string nowTimestamp();
