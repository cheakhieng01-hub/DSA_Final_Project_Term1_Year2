#pragma once

#include <string>
#include "structures/BookList.h"
#include "structures/StudentList.h"
#include "structures/BorrowList.h"
#include "structures/ReturnStack.h"
#include "structures/BookBST.h"

struct AppContext {
    BookList books;
    StudentList students;
    BorrowList borrows;
    ReturnStack recentReturns;
    BookBST bst;
};

enum class BorrowResult {
    OK,
    INVALID_STUDENT,
    INVALID_BOOK,
    NO_COPIES
};

enum class ReturnResult {
    RESTOCKED,
    RESERVED_FOR_NEXT,
    NOT_FOUND
};

// TODO(KEN, W5): borrow, reserve, and return operations
BorrowResult borrowBook(AppContext& ctx, const std::string& studentId,
                        const std::string& isbn, std::string& outBorrowId);

bool joinReservationQueue(AppContext& ctx, const std::string& studentId,
                          const std::string& isbn, int& outPosition);

ReturnResult returnByBorrowId(AppContext& ctx, const std::string& borrowId,
                              std::string& reservedFor);

ReturnResult returnByStudentAndIsbn(AppContext& ctx, const std::string& studentId,
                                    const std::string& isbn, std::string& reservedFor);
