#include "services/LibraryEngine.h"

BorrowResult borrowBook(AppContext& ctx, const std::string& studentId,
                        const std::string& isbn, std::string& outBorrowId) {
    (void)ctx;
    (void)studentId;
    (void)isbn;
    (void)outBorrowId;
    return BorrowResult::INVALID_STUDENT;
}

bool joinReservationQueue(AppContext& ctx, const std::string& studentId,
                          const std::string& isbn, int& outPosition) {
    (void)ctx;
    (void)studentId;
    (void)isbn;
    outPosition = 0;
    return false;
}

ReturnResult returnByBorrowId(AppContext& ctx, const std::string& borrowId,
                              std::string& reservedFor) {
    (void)ctx;
    (void)borrowId;
    (void)reservedFor;
    return ReturnResult::NOT_FOUND;
}

ReturnResult returnByStudentAndIsbn(AppContext& ctx, const std::string& studentId,
                                    const std::string& isbn, std::string& reservedFor) {
    (void)ctx;
    (void)studentId;
    (void)isbn;
    (void)reservedFor;
    return ReturnResult::NOT_FOUND;
}
