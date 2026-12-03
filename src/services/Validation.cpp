#include "services/Validation.h"

bool isValidISBN(const std::string& isbn) {
    (void)isbn;
    return false;
}

bool validateBook(const Book& book, std::string& errorMsg) {
    (void)book;
    errorMsg = "validateBook not implemented";
    return false;
}

std::string trim(const std::string& s) {
    return s;
}

bool isBlank(const std::string& s) {
    return s.empty();
}

bool isNonNegativeInt(const std::string& s) {
    (void)s;
    return false;
}

std::string todayDate() {
    return "0000-00-00";
}

std::string nowTimestamp() {
    return "0000-00-00 00:00";
}
