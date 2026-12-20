#pragma once

#include "structures/BookList.h"

// before(a, b) returns true when book a must come BEFORE book b.
typedef bool (*BookOrder)(const Book& a, const Book& b);

// Insertion sort that relinks the nodes (stable).
void sortBooks(BookList& books, BookOrder before);

// Comparison functions
bool byISBN(const Book& a, const Book& b);
bool byTitle(const Book& a, const Book& b);
bool byAvailable(const Book& a, const Book& b);

// Sorting options
void sortBooksByISBN(BookList& books);        // ascending
void sortBooksByTitle(BookList& books);       // A-Z
void sortBooksByAvailable(BookList& books);   // high to low
