#pragma once

#include "structures/BookList.h"

// TODO(KHEANG, W6): sort BookList in place
void sortBooksByISBN(BookList& books);
void sortBooksByTitle(BookList& books);
void sortBooksByAvailable(BookList& books);
