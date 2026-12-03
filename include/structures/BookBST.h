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

    // TODO(KEN, W7)
    void insert(BookNode* book);

    // TODO(KEN, W7): nullptr if not found
    BookNode* search(const std::string& isbn) const;

    // TODO(KEN, W7): needed when a book is removed
    bool remove(const std::string& isbn);

    // TODO(KEN, W7): build tree from BookList after loading CSV
    void rebuildFrom(const BookList& books);

    // TODO(KEN, W7)
    void clear();
};
