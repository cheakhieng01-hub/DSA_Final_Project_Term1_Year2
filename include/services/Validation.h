#pragma once

#include <cstddef>
#include <string>
#include "models/Book.h"

// ---- KHEANG, W4: book validation ----
bool isValidISBN(const std::string& isbn);
bool validateBook(const Book& book, std::string& errorMsg);

// ---- Text helpers (used by BookList and CatalogSort) ----
std::string toLowerStr(std::string s);
std::string fitText(const std::string& s, std::size_t width);

// ---- PHANEA, W9: input guards and date/time helpers ----
std::string trim(const std::string& s);
bool isBlank(const std::string& s);
bool isNonNegativeInt(const std::string& s);
std::string todayDate();
std::string nowTimestamp();
