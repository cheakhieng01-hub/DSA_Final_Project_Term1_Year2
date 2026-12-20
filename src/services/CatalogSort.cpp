#include "services/CatalogSort.h"
#include "services/Validation.h"

// Insertion sort on the linked list. We RELINK the nodes (we do not copy the
// books), so each book keeps its reservation queue. Equal books keep their order.
void sortBooks(BookList& books, BookOrder before) {
    BookNode* sorted = nullptr;               // new list, built one node at a time
    BookNode* cur = books.getHead();

    while (cur != nullptr) {
        BookNode* next = cur->next;           // remember the rest of the old list

        if (sorted == nullptr || before(cur->data, sorted->data)) {
            cur->next = sorted;               // goes to the front of the sorted list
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
