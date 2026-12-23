#include "services/Validation.h"
#include <cctype>
#include <cstddef>
#include <ctime>

// Accepts 13 digits (ISBN-13) or 9 digits + digit/'X' (ISBN-10)
bool isValidISBN(const std::string& isbn) {
    if (isbn.size() == 13) {
        for (char c : isbn)
            if (!std::isdigit(static_cast<unsigned char>(c))) return false;
        return true;
    }
    if (isbn.size() == 10) {
        for (int i = 0; i < 9; i++)
            if (!std::isdigit(static_cast<unsigned char>(isbn[i]))) return false;
        char last = isbn[9];
        return std::isdigit(static_cast<unsigned char>(last)) || last == 'X';
    }
    return false;
}

bool validateBook(const Book& book, std::string& errorMsg) {
    if (!isValidISBN(book.isbn)) {
        errorMsg = "ISBN must be 13 digits (or 10 characters for the old format).";
        return false;
    }
    if (isBlank(book.title))    { errorMsg = "Title cannot be empty.";    return false; }
    if (isBlank(book.author))   { errorMsg = "Author cannot be empty.";   return false; }
    if (isBlank(book.category)) { errorMsg = "Category cannot be empty."; return false; }
    if (book.totalCopies < 1)   { errorMsg = "Total copies must be at least 1."; return false; }
    if (book.availableCopies < 0 || book.availableCopies > book.totalCopies) {
        errorMsg = "Available copies must be between 0 and total copies.";
        return false;
    }
    errorMsg = "";
    return true;
}

std::string toLowerStr(std::string s) {
    for (char& c : s)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string fitText(const std::string& s, std::size_t width) {
    if (s.size() <= width) return s;
    return s.substr(0, width - 2) + "..";
}

std::string trim(const std::string& s) {
    std::size_t first = 0;
    while (first < s.size() && std::isspace(static_cast<unsigned char>(s[first]))) first++;
    std::size_t last = s.size();
    while (last > first && std::isspace(static_cast<unsigned char>(s[last - 1]))) last--;
    return s.substr(first, last - first);
}

bool isBlank(const std::string& s) {
    return trim(s).empty();
}

bool isNonNegativeInt(const std::string& s) {
    if (s.empty()) {
        return false;
    }
    for (char ch : s) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

std::string todayDate() {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    if (localTime == nullptr) {
        return "0000-00-00";
    }
    char buffer[32];
    if (std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", localTime) == 0) {
        return "0000-00-00";
    }
    return std::string(buffer);
}

std::string nowTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    if (localTime == nullptr) {
        return "0000-00-00 00:00";
    }
    char buffer[32];
    if (std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", localTime) == 0) {
        return "0000-00-00 00:00";
    }
    return std::string(buffer);
}
