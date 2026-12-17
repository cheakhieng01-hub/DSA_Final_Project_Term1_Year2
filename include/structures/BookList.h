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

    // Adds a node at the END without any checks (used by File I/O when loading).
    BookNode* appendUnchecked(const Book& book);

    bool addBook(const Book& book);
    BookNode* findByISBN(const std::string& isbn) const;
    std::vector<BookNode*> searchByTitle(const std::string& title) const;
    std::vector<BookNode*> searchByAuthor(const std::string& author) const;
    bool updateBook(const Book& book);
    bool removeBook(const std::string& isbn, const BorrowList& borrows);
    void displayAll() const;
    void displayAvailability(const std::string& isbn) const;

    BookNode* getHead() const;
    void setHead(BookNode* h);
    int size() const;
    void setSize(int n);
};
