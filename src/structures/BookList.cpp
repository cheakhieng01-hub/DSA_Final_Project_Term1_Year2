#include "structures/BookList.h"
#include "structures/BorrowList.h"

BookList::BookList() {}

BookList::~BookList() {
    // TODO(PHANEA, W9): free all nodes
}

bool BookList::addBook(const Book& book) {
    (void)book;
    return false;
}

BookNode* BookList::findByISBN(const std::string& isbn) const {
    (void)isbn;
    return nullptr;
}

std::vector<BookNode*> BookList::searchByTitle(const std::string& title) const {
    (void)title;
    return {};
}

std::vector<BookNode*> BookList::searchByAuthor(const std::string& author) const {
    (void)author;
    return {};
}

bool BookList::updateBook(const Book& book) {
    (void)book;
    return false;
}

bool BookList::removeBook(const std::string& isbn, const BorrowList& borrows) {
    (void)isbn;
    (void)borrows;
    return false;
}

void BookList::displayAll() const {}

void BookList::displayAvailability(const std::string& isbn) const {
    (void)isbn;
}

BookNode* BookList::getHead() const {
    return head;
}

void BookList::setHead(BookNode* h) {
    head = h;
}

int BookList::size() const {
    return count;
}

void BookList::setSize(int n) {
    count = n;
}
