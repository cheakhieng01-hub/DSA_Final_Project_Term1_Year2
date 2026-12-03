#pragma once

#include <string>
#include <vector>
#include "models/Book.h"
#include "structures/ReservationQueue.h"

class BorrowList;

struct BookNode {
    Book data;
    ReservationQueue reservations;
    BookNode* next = nullptr;
};

class BookList {
private:
    BookNode* head = nullptr;
    int count = 0;

public:
    BookList();
    ~BookList();

    // TODO(KHEANG, W4): validate, reject duplicate ISBN, then insert
    bool addBook(const Book& book);

    // TODO(KHEANG, W4): find by ISBN (linear walk), nullptr if not found
    BookNode* findByISBN(const std::string& isbn) const;

    // TODO(KHEANG, W4): linear search by title / author
    std::vector<BookNode*> searchByTitle(const std::string& title) const;
    std::vector<BookNode*> searchByAuthor(const std::string& author) const;

    // TODO(KHEANG, W4): replace details of an existing book
    bool updateBook(const Book& book);

    // TODO(KHEANG, W4): remove only if no active borrow records exist
    bool removeBook(const std::string& isbn, const BorrowList& borrows);

    // TODO(KHEANG, W4): print all books in a formatted table
    void displayAll() const;

    // TODO(KHEANG, W4): print total / borrowed / available copies of one book
    void displayAvailability(const std::string& isbn) const;

    BookNode* getHead() const;
    void setHead(BookNode* h);
    int size() const;
    void setSize(int n);
};
