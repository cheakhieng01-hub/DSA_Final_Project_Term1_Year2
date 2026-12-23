#pragma once

#include <string>
#include "structures/BookList.h"

struct BSTNode {
    std::string isbn;
    BookNode* book = nullptr;
    BSTNode* left = nullptr;
    BSTNode* right = nullptr;
};

class BookBST {
private:
    BSTNode* root = nullptr;

public:
    BookBST();
    ~BookBST();

    void insert(BookNode* book);
    BookNode* search(const std::string& isbn) const;
    bool remove(const std::string& isbn);
    void rebuildFrom(const BookList& books);
    void clear();
};
