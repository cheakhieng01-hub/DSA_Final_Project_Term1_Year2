#include "services/FileIO.h"
#include "services/Validation.h"
#include <cstddef>
#include <fstream>
#include <string>
#include <vector>

namespace {

std::string cleanCSVLine(std::string line, bool stripBom = false) {
    if (stripBom && line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF) {
        line.erase(0, 3);
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return line;
}

bool parseNonNegativeInt(const std::string& raw, int& outValue) {
    std::string text = trim(raw);
    if (!isNonNegativeInt(text)) {
        return false;
    }
    try {
        outValue = std::stoi(text);
        return outValue >= 0;
    } catch (...) {
        return false;
    }
}

int extractBorrowNumber(const std::string& borrowId) {
    if (borrowId.size() < 2 || (borrowId[0] != 'B' && borrowId[0] != 'b')) {
        return 0;
    }
    int num = 0;
    if (parseNonNegativeInt(borrowId.substr(1), num)) {
        return num;
    }
    return 0;
}

}  // namespace

std::vector<std::string> splitCSV(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;

    for (std::size_t i = 0; i < line.length(); i++) {
        char ch = line[i];

        if (ch == '"') {
            if (inQuotes && i + 1 < line.length() && line[i + 1] == '"') {
                field += '"';
                i++;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (ch == ',' && !inQuotes) {
            fields.push_back(field);
            field.clear();
        } else {
            field += ch;
        }
    }

    fields.push_back(field);
    return fields;
}

std::string escapeCSV(const std::string& value) {
    std::string result = "\"";

    for (char ch : value) {
        if (ch == '"') {
            result += "\"\"";
        } else {
            result += ch;
        }
    }

    result += "\"";
    return result;
}

bool loadBooks(BookList& books, const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    if (!std::getline(file, line)) {
        return file.eof() && !file.bad();
    }

    line = trim(cleanCSVLine(line, true));
    if (line.empty()) {
        return true;
    }
    if (line != "isbn,title,author,category,totalCopies,availableCopies") {
        return false;
    }

    std::vector<Book> loadedBooks;

    while (std::getline(file, line)) {
        line = cleanCSVLine(line);
        if (isBlank(line)) {
            continue;
        }

        std::vector<std::string> fields = splitCSV(line);
        if (fields.size() != 6) {
            return false;
        }

        Book book;
        book.isbn = trim(fields[0]);
        book.title = trim(fields[1]);
        book.author = trim(fields[2]);
        book.category = trim(fields[3]);

        if (isBlank(book.isbn) || isBlank(book.title) ||
            isBlank(book.author) || isBlank(book.category)) {
            return false;
        }

        if (!parseNonNegativeInt(fields[4], book.totalCopies) ||
            !parseNonNegativeInt(fields[5], book.availableCopies)) {
            return false;
        }

        if (book.availableCopies > book.totalCopies) {
            return false;
        }

        if (books.findByISBN(book.isbn) != nullptr) {
            return false;
        }

        for (const Book& existing : loadedBooks) {
            if (existing.isbn == book.isbn) {
                return false;
            }
        }

        loadedBooks.push_back(book);
    }

    if (file.bad()) {
        return false;
    }

    for (const Book& book : loadedBooks) {
        books.appendUnchecked(book);
    }

    return true;
}

bool loadStudents(StudentList& students, const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    if (!std::getline(file, line)) {
        return file.eof() && !file.bad();
    }

    line = trim(cleanCSVLine(line, true));
    if (line.empty()) {
        return true;
    }
    if (line != "studentId,fullName,major") {
        return false;
    }

    std::vector<Student> loadedStudents;

    while (std::getline(file, line)) {
        line = cleanCSVLine(line);
        if (isBlank(line)) {
            continue;
        }

        std::vector<std::string> fields = splitCSV(line);
        if (fields.size() != 3) {
            return false;
        }

        Student student;
        student.studentId = trim(fields[0]);
        student.fullName = trim(fields[1]);
        student.major = trim(fields[2]);

        if (isBlank(student.studentId) ||
            isBlank(student.fullName) ||
            isBlank(student.major)) {
            return false;
        }

        if (students.findById(student.studentId) != nullptr) {
            return false;
        }

        for (const Student& existing : loadedStudents) {
            if (existing.studentId == student.studentId) {
                return false;
            }
        }

        loadedStudents.push_back(student);
    }

    if (file.bad()) {
        return false;
    }

    for (std::size_t i = loadedStudents.size(); i > 0; --i) {
        if (!students.addStudent(loadedStudents[i - 1])) {
            return false;
        }
    }

    return true;
}

bool loadBorrows(BorrowList& borrows, const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    if (!std::getline(file, line)) {
        return file.eof() && !file.bad();
    }

    line = trim(cleanCSVLine(line, true));
    if (line.empty()) {
        return true;
    }
    if (line != "borrowId,studentId,isbn,borrowDate,returnDate,status") {
        return false;
    }

    std::vector<BorrowRecord> loadedRecords;
    int maxBorrowNum = 0;

    for (const BorrowNode* cur = borrows.getHead(); cur != nullptr; cur = cur->next) {
        int num = extractBorrowNumber(cur->data.borrowId);
        if (num > maxBorrowNum) {
            maxBorrowNum = num;
        }
    }

    while (std::getline(file, line)) {
        line = cleanCSVLine(line);
        if (isBlank(line)) {
            continue;
        }

        std::vector<std::string> fields = splitCSV(line);
        if (fields.size() != 6) {
            return false;
        }

        BorrowRecord record;
        record.borrowId = trim(fields[0]);
        record.studentId = trim(fields[1]);
        record.isbn = trim(fields[2]);
        record.borrowDate = trim(fields[3]);
        record.returnDate = trim(fields[4]);  // Blank while status is "Borrowed"
        record.status = trim(fields[5]);

        if (isBlank(record.borrowId) || isBlank(record.studentId) ||
            isBlank(record.isbn) || isBlank(record.borrowDate) ||
            isBlank(record.status)) {
            return false;
        }

        if (record.status != "Borrowed" && record.status != "Returned") {
            return false;
        }

        if (borrows.findById(record.borrowId) != nullptr) {
            return false;
        }

        for (const BorrowRecord& existing : loadedRecords) {
            if (existing.borrowId == record.borrowId) {
                return false;
            }
        }

        int num = extractBorrowNumber(record.borrowId);
        if (num > maxBorrowNum) {
            maxBorrowNum = num;
        }

        loadedRecords.push_back(record);
    }

    if (file.bad()) {
        return false;
    }

    for (const BorrowRecord& record : loadedRecords) {
        borrows.addRecord(record);
    }

    if (maxBorrowNum > 0) {
        borrows.setNextNumber(maxBorrowNum + 1);
    }

    return true;
}

bool loadReservations(BookList& books, const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    if (!std::getline(file, line)) {
        return file.eof() && !file.bad();
    }

    line = trim(cleanCSVLine(line, true));
    if (line.empty()) {
        return true;
    }
    if (line != "isbn,studentId,requestTimestamp") {
        return false;
    }

    struct PendingReservation {
        std::string isbn;
        std::string studentId;
        std::string timestamp;
    };
    std::vector<PendingReservation> loaded;

    while (std::getline(file, line)) {
        line = cleanCSVLine(line);
        if (isBlank(line)) {
            continue;
        }

        std::vector<std::string> fields = splitCSV(line);
        if (fields.size() != 3) {
            return false;
        }

        PendingReservation item;
        item.isbn = trim(fields[0]);
        item.studentId = trim(fields[1]);
        item.timestamp = trim(fields[2]);

        if (isBlank(item.isbn) || isBlank(item.studentId) || isBlank(item.timestamp)) {
            return false;
        }

        loaded.push_back(item);
    }

    if (file.bad()) {
        return false;
    }

    for (const PendingReservation& item : loaded) {
        BookNode* book = books.findByISBN(item.isbn);
        if (book != nullptr) {
            book->reservations.enqueue(item.studentId, item.timestamp);
        }
    }

    return true;
}

bool saveBooks(const BookList& books, const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) {
        return false;
    }

    file << "isbn,title,author,category,totalCopies,availableCopies\n";
    const BookNode* current = books.getHead();

    while (current != nullptr) {
        file << escapeCSV(current->data.isbn) << ",";
        file << escapeCSV(current->data.title) << ",";
        file << escapeCSV(current->data.author) << ",";
        file << escapeCSV(current->data.category) << ",";
        file << current->data.totalCopies << ",";
        file << current->data.availableCopies << "\n";

        current = current->next;
    }

    file.close();
    return !file.fail();
}

bool saveStudents(const StudentList& students, const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) {
        return false;
    }

    file << "studentId,fullName,major\n";
    const StudentNode* current = students.getHead();

    while (current != nullptr) {
        file << escapeCSV(current->data.studentId) << ",";
        file << escapeCSV(current->data.fullName) << ",";
        file << escapeCSV(current->data.major) << "\n";

        current = current->next;
    }

    file.close();
    return !file.fail();
}

bool saveBorrows(const BorrowList& borrows, const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) {
        return false;
    }

    file << "borrowId,studentId,isbn,borrowDate,returnDate,status\n";
    const BorrowNode* current = borrows.getHead();

    while (current != nullptr) {
        file << escapeCSV(current->data.borrowId) << ",";
        file << escapeCSV(current->data.studentId) << ",";
        file << escapeCSV(current->data.isbn) << ",";
        file << escapeCSV(current->data.borrowDate) << ",";
        file << escapeCSV(current->data.returnDate) << ",";
        file << escapeCSV(current->data.status) << "\n";

        current = current->next;
    }

    file.close();
    return !file.fail();
}

bool saveReservations(const BookList& books, const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) {
        return false;
    }

    file << "isbn,studentId,requestTimestamp\n";
    const BookNode* book = books.getHead();

    while (book != nullptr) {
        const ReservationNode* res = book->reservations.getFront();
        while (res != nullptr) {
            file << escapeCSV(book->data.isbn) << ",";
            file << escapeCSV(res->studentId) << ",";
            file << escapeCSV(res->requestTimestamp) << "\n";
            res = res->next;
        }
        book = book->next;
    }

    file.close();
    return !file.fail();
}