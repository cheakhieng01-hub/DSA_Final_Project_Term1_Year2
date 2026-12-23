#include "services/CatalogSort.h"
#include "services/Validation.h"

// Insertion sort by relinking nodes so each book keeps its reservation queue
void sortBooks(BookList& books, BookOrder before) {
    BookNode* sorted = nullptr;
    BookNode* cur = books.getHead();

    while (cur != nullptr) {
        BookNode* next = cur->next;

        if (sorted == nullptr || before(cur->data, sorted->data)) {
            cur->next = sorted;
            sorted = cur;
        } else {
            BookNode* p = sorted;
            while (p->next != nullptr && !before(cur->data, p->next->data)) {
                p = p->next;
            }
            cur->next = p->next;
            p->next = cur;
        }
        cur = next;
    }
    books.setHead(sorted);
}

bool byISBN(const Book& a, const Book& b) {
    return a.isbn < b.isbn;
}

bool byTitle(const Book& a, const Book& b) {
    return toLowerStr(a.title) < toLowerStr(b.title);
}

bool byAvailable(const Book& a, const Book& b) {
    return a.availableCopies > b.availableCopies;
}

void sortBooksByISBN(BookList& books)      { sortBooks(books, byISBN); }
void sortBooksByTitle(BookList& books)     { sortBooks(books, byTitle); }
void sortBooksByAvailable(BookList& books) { sortBooks(books, byAvailable); }
