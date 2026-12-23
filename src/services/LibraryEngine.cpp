#include "services/LibraryEngine.h"
#include "services/Validation.h"

namespace {

BookNode* lookupBook(const AppContext& ctx, const std::string& isbn) {
    BookNode* node = ctx.bst.search(isbn);
    return (node != nullptr) ? node : ctx.books.findByISBN(isbn);
}

}

BorrowResult borrowBook(AppContext& ctx, const std::string& studentId,
                        const std::string& isbn, std::string& outBorrowId) {
    outBorrowId.clear();

    if (ctx.students.findById(studentId) == nullptr) {
        return BorrowResult::INVALID_STUDENT;
    }

    BookNode* bookNode = lookupBook(ctx, isbn);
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

    if (ctx.students.findById(studentId) == nullptr) {
        return false;
    }

    BookNode* bookNode = lookupBook(ctx, isbn);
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

    BookNode* bookNode = lookupBook(ctx, recordNode->data.isbn);
    if (bookNode != nullptr) {
        // Hand the returned copy straight to the next valid student waiting in queue
        while (!bookNode->reservations.isEmpty()) {
            std::string nextStudent;
            if (bookNode->reservations.dequeue(nextStudent) &&
                ctx.students.findById(nextStudent) != nullptr) {
                BorrowRecord nextRecord;
                nextRecord.borrowId = ctx.borrows.generateBorrowId();
                nextRecord.studentId = nextStudent;
                nextRecord.isbn = recordNode->data.isbn;
                nextRecord.borrowDate = todayDate();
                nextRecord.returnDate = "";
                nextRecord.status = "Borrowed";
                ctx.borrows.addRecord(nextRecord);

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
