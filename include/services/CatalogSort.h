#pragma once

#include "structures/BookList.h"

typedef bool (*BookOrder)(const Book& a, const Book& b);

// Stable insertion sort that relinks nodes in place
void sortBooks(BookList& books, BookOrder before);

bool byISBN(const Book& a, const Book& b);
bool byTitle(const Book& a, const Book& b);
bool byAvailable(const Book& a, const Book& b);

void sortBooksByISBN(BookList& books);
void sortBooksByTitle(BookList& books);
void sortBooksByAvailable(BookList& books);
