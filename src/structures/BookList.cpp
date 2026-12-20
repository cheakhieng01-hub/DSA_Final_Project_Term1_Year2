#include "structures/BookList.h"
#include "structures/BorrowList.h"
#include "services/Validation.h"
#include <iostream>
#include <iomanip>
#include <cctype>

BookList::BookList() {}

BookList::~BookList() {
    // TODO(PHANEA, W9): free all nodes
    BookNode* current = head;
    while (current != nullptr) {
        BookNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    count = 0;
}

// Adds a node at the END of the list WITHOUT checking anything.
// Used by File I/O when loading books.csv.
BookNode* BookList::appendUnchecked(const Book& book) {
    BookNode* node = new BookNode;
    node->data = book;
    if (head == nullptr) {
        head = node;
    } else {
        BookNode* cur = head;
        while (cur->next != nullptr) cur = cur->next;   // walk to the last node
        cur->next = node;
    }
    count++;
    return node;
}

// Register a NEW book. A new book starts with all copies available.
// Returns false if the data is invalid or the ISBN already exists.
// (Call validateBook() yourself first if you need the error message.)
bool BookList::addBook(const Book& book) {
    Book b = book;
    b.availableCopies = b.totalCopies;
    std::string err;
    if (!validateBook(b, err)) return false;
    if (findByISBN(b.isbn) != nullptr) return false;     // ISBN must be unique

    appendUnchecked(b);
    return true;
}

// Linear walk through the list. nullptr if not found.
BookNode* BookList::findByISBN(const std::string& isbn) const {
    for (BookNode* cur = head; cur != nullptr; cur = cur->next)
        if (cur->data.isbn == isbn) return cur;
    return nullptr;
}

// Linear search, partial and case-insensitive ("clean" finds "Clean Code").
std::vector<BookNode*> BookList::searchByTitle(const std::string& title) const {
    std::vector<BookNode*> results;
    std::string key = toLowerStr(trim(title));
    if (key.empty()) return results;
    for (BookNode* cur = head; cur != nullptr; cur = cur->next)
        if (toLowerStr(cur->data.title).find(key) != std::string::npos)
            results.push_back(cur);
    return results;
}

std::vector<BookNode*> BookList::searchByAuthor(const std::string& author) const {
    std::vector<BookNode*> results;
    std::string key = toLowerStr(trim(author));
    if (key.empty()) return results;
    for (BookNode* cur = head; cur != nullptr; cur = cur->next)
        if (toLowerStr(cur->data.author).find(key) != std::string::npos)
            results.push_back(cur);
    return results;
}

// Change title / author / category / total copies of an existing book.
// The ISBN is the key, so it cannot change.
// Copies already borrowed stay borrowed: available = newTotal - borrowed.
bool BookList::updateBook(const Book& book) {
    BookNode* node = findByISBN(book.isbn);
    if (node == nullptr) return false;

    Book check = book;
    check.availableCopies = check.totalCopies;       // only checking the other fields
    std::string err;
    if (!validateBook(check, err)) return false;

    int borrowed = node->data.totalCopies - node->data.availableCopies;
    if (book.totalCopies < borrowed) return false;    // cannot go below borrowed copies

    node->data.title           = book.title;
    node->data.author          = book.author;
    node->data.category        = book.category;
    node->data.totalCopies     = book.totalCopies;
    node->data.availableCopies = book.totalCopies - borrowed;
    return true;
}

// Remove a book. Only allowed when it has NO active borrow records.
bool BookList::removeBook(const std::string& isbn, const BorrowList& borrows) {
    if (borrows.hasActiveForBook(isbn)) return false;   // someone still has a copy
    BookNode* prev = nullptr;
    BookNode* cur  = head;
    while (cur != nullptr && cur->data.isbn != isbn) {   // find the node
        prev = cur;
        cur  = cur->next;
    }
    if (cur == nullptr) return false;                    // not found
    if (prev == nullptr) head = cur->next;               // removing the first node
    else                 prev->next = cur->next;
    delete cur;
    count--;
    return true;
}

// Print all books in a table.
void BookList::displayAll() const {
    std::cout << std::left
              << std::setw(15) << "ISBN" << std::setw(26) << "Title" << std::setw(20) << "Author"
              << std::setw(16) << "Category" << std::setw(7) << "Total" << "Available" << std::endl;
    std::cout << std::string(91, '-') << std::endl;
    for (BookNode* cur = head; cur != nullptr; cur = cur->next) {
        const Book& b = cur->data;
        std::cout << std::left
                  << std::setw(15) << b.isbn
                  << std::setw(26) << fitText(b.title, 25)
                  << std::setw(20) << fitText(b.author, 19)
                  << std::setw(16) << fitText(b.category, 15)
                  << std::setw(7)  << b.totalCopies
                  << b.availableCopies << std::endl;
    }
    if (head == nullptr) std::cout << "(no books registered)" << std::endl;
}

// Print total / borrowed / available copies of one book.
void BookList::displayAvailability(const std::string& isbn) const {
    BookNode* node = findByISBN(isbn);
    if (node == nullptr) { std::cout << "Book not found." << std::endl; return; }
    const Book& b = node->data;
    int borrowed = b.totalCopies - b.availableCopies;
    if (borrowed < 0) borrowed = 0;
    std::cout << b.title << " (" << b.isbn << ")" << std::endl;
    std::cout << "  Total copies    : " << b.totalCopies << std::endl;
    std::cout << "  Borrowed copies : " << borrowed << std::endl;
    std::cout << "  Available copies: " << b.availableCopies << std::endl;
    std::cout << "  Reservations    : " << node->reservations.size() << std::endl;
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
