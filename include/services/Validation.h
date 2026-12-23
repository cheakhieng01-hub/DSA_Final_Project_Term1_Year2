#pragma once

#include <cstddef>
#include <string>
#include "models/Book.h"

bool isValidISBN(const std::string& isbn);
bool validateBook(const Book& book, std::string& errorMsg);

std::string toLowerStr(std::string s);
std::string fitText(const std::string& s, std::size_t width);
std::string trim(const std::string& s);
bool isBlank(const std::string& s);
bool isNonNegativeInt(const std::string& s);

std::string todayDate();
std::string nowTimestamp();
