#include "services/Validation.h"
#include<ctime>
#include <cctype>
#include <cstddef>
//Kheang
bool isValidISBN(const std::string& isbn) {
    (void)isbn;
    return false;
}

bool validateBook(const Book& book, std::string& errorMsg) {
    (void)book;
    errorMsg = "validateBook not implemented";
    return false;
}
//Phanea
std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.length() && std::isspace(static_cast<unsigned char>(s[start]))) {
        start++;
    }

    if (start == s.length()) {
        return "";
    }

    std::size_t end = s.length() - 1;
    while (end > start && std::isspace(static_cast<unsigned char>(s[end]))) {
        end--;
    }

    return s.substr(start, end - start + 1);
}

bool isBlank(const std::string& s) {
    return trim(s).empty();
}

bool isNonNegativeInt(const std::string& s) {
    //(void)s;
    if(s.empty()){
    return false;
    }
    for(char ch:s){
        if(!std::isdigit(static_cast<unsigned char>(ch))){
            return false;
        }
    }
    return true;
}

std::string todayDate() {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);

    if (localTime == nullptr){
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
