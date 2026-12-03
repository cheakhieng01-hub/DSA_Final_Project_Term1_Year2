#pragma once

#include <string>

struct Book {
    std::string isbn;
    std::string title;
    std::string author;
    std::string category;
    int totalCopies = 0;
    int availableCopies = 0;
};
