#include "services/LibraryEngine.h"
#include "services/Validation.h"

BorrowResult borrowBook(AppContext& ctx, const std::string& studentId,
                        const std::string& isbn, std::string& outBorrowId) {
    outBorrowId.clear();

    StudentNode* studentNode = ctx.students.findById(studentId);
    if (studentNode == nullptr) {
        return BorrowResult::INVALID_STUDENT;
    }

    BookNode* bookNode = ctx.books.findByISBN(isbn);
    if (bookNode == nullptr) {
        return BorrowResult::INVALID_BOOK;
    }

    if (bookNode->data.availableCopies <= 0) {
        return BorrowResult::NO_COPIES;
    }

    bookNode->data.availableCopies--;
    outBorrowId = ctx.borrows.generateBorrowId();

    BorrowRecord record;
    record.borrowId = outBorrowId;
    record.studentId = studentId;
    record.isbn = isbn;
    record.borrowDate = todayDate();
    record.returnDate = "";
    record.status = "Borrowed";

    ctx.borrows.addRecord(record);
    return BorrowResult::OK;
}

bool joinReservationQueue(AppContext& ctx, const std::string& studentId,
                          const std::string& isbn, int& outPosition) {
    outPosition = 0;

    StudentNode* studentNode = ctx.students.findById(studentId);
    if (studentNode == nullptr) {
        return false;
    }

    BookNode* bookNode = ctx.books.findByISBN(isbn);
    if (bookNode == nullptr) {
        return false;
    }

    if (!bookNode->reservations.enqueue(studentId, nowTimestamp())) {
        return false;
    }

    outPosition = bookNode->reservations.positionOf(studentId);
    return true;
}

ReturnResult returnByBorrowId(AppContext& ctx, const std::string& borrowId,
                              std::string& reservedFor) {
    reservedFor.clear();

    BorrowNode* recordNode = ctx.borrows.findById(borrowId);
    if (recordNode == nullptr || recordNode->data.status != "Borrowed") {
        return ReturnResult::NOT_FOUND;
    }

    recordNode->data.status = "Returned";
    recordNode->data.returnDate = todayDate();

    ReturnEntry entry;
    entry.borrowId = recordNode->data.borrowId;
    entry.isbn = recordNode->data.isbn;
    entry.studentId = recordNode->data.studentId;
    entry.returnDate = recordNode->data.returnDate;
    ctx.recentReturns.push(entry);

    BookNode* bookNode = ctx.books.findByISBN(recordNode->data.isbn);
    if (bookNode != nullptr) {
        if (!bookNode->reservations.isEmpty()) {
            std::string nextStudent;
            if (bookNode->reservations.dequeue(nextStudent)) {
                reservedFor = nextStudent;
                return ReturnResult::RESERVED_FOR_NEXT;
            }
        }
        bookNode->data.availableCopies++;
    }

    return ReturnResult::RESTOCKED;
}

ReturnResult returnByStudentAndIsbn(AppContext& ctx, const std::string& studentId,
                                    const std::string& isbn, std::string& reservedFor) {
    reservedFor.clear();

    BorrowNode* recordNode = ctx.borrows.findActive(studentId, isbn);
    if (recordNode == nullptr) {
        return ReturnResult::NOT_FOUND;
    }

    return returnByBorrowId(ctx, recordNode->data.borrowId, reservedFor);
}
