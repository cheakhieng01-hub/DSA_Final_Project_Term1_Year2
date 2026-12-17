#include "services/FileIO.h"
#include <string>
#include <vector>
#include <fstream>
#include <cstddef>
#include "services/Validation.h"


std::vector<std::string> splitCSV(const std::string& line) {
    //(void)line;
    //return {};
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;

    for (std:: size_t i = 0; i < line.length(); i++) {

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
    (void)books;
    (void)path;
    return false;
}

bool loadStudents(StudentList& students, const std::string& path) {
    //(void)students;
   // (void)path;
   // return false;
    std::ifstream file(path);

    if (!file.is_open()) {
        return false;
    }

    std::string line;

    // Check CSV header
    if (!std::getline(file, line)) {
        return file.eof() && !file.bad();
    }

    if (line != "studentId,fullName,major") {
        return false;
    }

    std::vector<Student> loadedStudents;

    // Read student records
    while (std::getline(file, line)) {

        if (line.empty()) {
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

        // Check blank fields
        if (isBlank(student.studentId) ||
            isBlank(student.fullName) ||
            isBlank(student.major)) {
            return false;
        }

        // Check duplicate ID in existing StudentList
        if (students.findById(student.studentId) != nullptr) {
            return false;
        }

        // Check duplicate ID in loadedStudents
        for (const Student& existing : loadedStudents) {

            if (existing.studentId == student.studentId) {
                return false;
            }
        }

        loadedStudents.push_back(student);
    }

    // Check file reading error
    if (file.bad()) {
        return false;
    }

    // Insert only after all records pass validation
    for (std::size_t i = loadedStudents.size(); i > 0; --i) {

        if (!students.addStudent(loadedStudents[i - 1])) {
            return false;
        }
    }

    return true;
}

bool loadBorrows(BorrowList& borrows, const std::string& path) {
    (void)borrows;
    (void)path;
    return false;
}

bool loadReservations(BookList& books, const std::string& path) {
    (void)books;
    (void)path;
    return false;
}

bool saveBooks(const BookList& books, const std::string& path) {
    //(void)books;
    //(void)path;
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
    //(void)students;
    //(void)path;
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

    return  !file.fail();
 
}

bool saveBorrows(const BorrowList& borrows, const std::string& path) {
    //(void)borrows;
    //(void)path;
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
    (void)books;
    (void)path;
    return false;
}
