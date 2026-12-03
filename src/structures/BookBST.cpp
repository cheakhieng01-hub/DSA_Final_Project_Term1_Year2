#include "structures/BookBST.h"

BookBST::BookBST() {}

BookBST::~BookBST() {
    // TODO(PHANEA, W9): free all nodes
}

void BookBST::insert(BookNode* book) {
    (void)book;
}

BookNode* BookBST::search(const std::string& isbn) const {
    (void)isbn;
    return nullptr;
}

bool BookBST::remove(const std::string& isbn) {
    (void)isbn;
    return false;
}

void BookBST::rebuildFrom(const BookList& books) {
    (void)books;
}

void BookBST::clear() {}
