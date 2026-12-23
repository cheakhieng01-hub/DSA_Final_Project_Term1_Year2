#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "ui/Menu.h"
#include "services/Validation.h"
#include "services/CatalogSort.h"

namespace {

std::string readText(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
        return "";
    }
    return trim(line);
}

int readMenuChoice(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::string line;
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return minVal;
        }
        line = trim(line);
        if (isNonNegativeInt(line)) {
            try {
                int value = std::stoi(line);
                if (value >= minVal && value <= maxVal) {
                    return value;
                }
            } catch (...) {
            }
        }
        std::cout << "Invalid choice. Please enter a number from "
                  << minVal << " to " << maxVal << ".\n";
    }
}

int readNonNegativeInt(const std::string& prompt) {
    while (true) {
        std::string line;
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return 0;
        }
        line = trim(line);
        if (isNonNegativeInt(line)) {
            try {
                return std::stoi(line);
            } catch (...) {
            }
        }
        std::cout << "Invalid input. Please enter a non-negative integer.\n";
    }
}

bool readYesNo(const std::string& prompt) {
    while (true) {
        std::string answer = readText(prompt);
        if (answer == "y" || answer == "Y" || answer == "yes" || answer == "YES") {
            return true;
        }
        if (answer == "n" || answer == "N" || answer == "no" || answer == "NO") {
            return false;
        }
        std::cout << "Please enter y or n.\n";
    }
}

void pauseScreen() {
    std::cout << "\nPress Enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

BookNode* findBookByISBN(const AppContext& ctx, const std::string& isbn) {
    BookNode* node = ctx.bst.search(isbn);
    if (node == nullptr) {
        node = ctx.books.findByISBN(isbn);
    }
    return node;
}

void printBookDetails(const BookNode* node) {
    if (node == nullptr) {
        return;
    }
    std::cout << "ISBN             : " << node->data.isbn << "\n";
    std::cout << "Title            : " << node->data.title << "\n";
    std::cout << "Author           : " << node->data.author << "\n";
    std::cout << "Category         : " << node->data.category << "\n";
    std::cout << "Total Copies     : " << node->data.totalCopies << "\n";
    std::cout << "Available Copies : " << node->data.availableCopies << "\n";
}

void printBookTable(const std::vector<BookNode*>& results) {
    if (results.empty()) {
        std::cout << "No matching books found.\n";
        return;
    }

    std::cout << std::left
              << std::setw(16) << "ISBN"
              << std::setw(28) << "Title"
              << std::setw(22) << "Author"
              << std::setw(16) << "Category"
              << std::setw(12) << "Avail/Total" << "\n";
    std::cout << std::string(94, '-') << "\n";

    for (const BookNode* node : results) {
        if (node == nullptr) {
            continue;
        }
        std::string copies = std::to_string(node->data.availableCopies) + "/" +
                             std::to_string(node->data.totalCopies);
        std::cout << std::left
                  << std::setw(16) << node->data.isbn
                  << std::setw(28) << node->data.title
                  << std::setw(22) << node->data.author
                  << std::setw(16) << node->data.category
                  << std::setw(12) << copies << "\n";
    }
}

void handleAddStudent(AppContext& ctx) {
    std::cout << "\n--- Add New Student ---\n";
    std::string id = readText("Student ID: ");
    std::string name = readText("Full Name: ");
    std::string major = readText("Major: ");

    if (isBlank(id) || isBlank(name) || isBlank(major)) {
        std::cout << "Error: Student ID, Full Name, and Major cannot be blank.\n";
        return;
    }

    if (ctx.students.findById(id) != nullptr) {
        std::cout << "Error: Student ID \"" << id << "\" already exists.\n";
        return;
    }

    Student student;
    student.studentId = id;
    student.fullName = name;
    student.major = major;

    if (ctx.students.addStudent(student)) {
        std::cout << "Student \"" << id << "\" added successfully.\n";
    } else {
        std::cout << "Error: Failed to add student.\n";
    }
}

void handleViewAllStudents(const AppContext& ctx) {
    std::cout << "\n--- All Students (" << ctx.students.size() << ") ---\n";
    const StudentNode* current = ctx.students.getHead();
    if (current == nullptr) {
        std::cout << "No students registered yet.\n";
        return;
    }

    std::cout << std::left
              << std::setw(14) << "Student ID"
              << std::setw(28) << "Full Name"
              << std::setw(22) << "Major" << "\n";
    std::cout << std::string(64, '-') << "\n";

    while (current != nullptr) {
        std::cout << std::left
                  << std::setw(14) << current->data.studentId
                  << std::setw(28) << current->data.fullName
                  << std::setw(22) << current->data.major << "\n";
        current = current->next;
    }
}

void handleFindStudent(const AppContext& ctx) {
    std::cout << "\n--- Find Student by ID ---\n";
    std::string id = readText("Enter Student ID: ");
    if (isBlank(id)) {
        std::cout << "Error: Student ID cannot be blank.\n";
        return;
    }

    const StudentNode* node = ctx.students.findById(id);
    if (node == nullptr) {
        std::cout << "Student \"" << id << "\" not found.\n";
        return;
    }

    std::cout << "Student ID : " << node->data.studentId << "\n";
    std::cout << "Full Name  : " << node->data.fullName << "\n";
    std::cout << "Major      : " << node->data.major << "\n";
}

void handleUpdateStudent(AppContext& ctx) {
    std::cout << "\n--- Update Student ---\n";
    std::string id = readText("Enter Student ID to update: ");
    if (isBlank(id)) {
        std::cout << "Error: Student ID cannot be blank.\n";
        return;
    }

    const StudentNode* existing = ctx.students.findById(id);
    if (existing == nullptr) {
        std::cout << "Student \"" << id << "\" not found.\n";
        return;
    }

    std::cout << "Current Name  : " << existing->data.fullName << "\n";
    std::cout << "Current Major : " << existing->data.major << "\n";

    std::string newName = readText("New Full Name: ");
    std::string newMajor = readText("New Major: ");

    if (isBlank(newName) || isBlank(newMajor)) {
        std::cout << "Error: Full Name and Major cannot be blank.\n";
        return;
    }

    Student updated;
    updated.studentId = id;
    updated.fullName = newName;
    updated.major = newMajor;

    if (ctx.students.updateStudent(updated)) {
        std::cout << "Student \"" << id << "\" updated successfully.\n";
    } else {
        std::cout << "Error: Failed to update student.\n";
    }
}

void handleRemoveStudent(AppContext& ctx) {
    std::cout << "\n--- Remove Student ---\n";
    std::string id = readText("Enter Student ID to remove: ");
    if (isBlank(id)) {
        std::cout << "Error: Student ID cannot be blank.\n";
        return;
    }

    if (ctx.students.findById(id) == nullptr) {
        std::cout << "Student \"" << id << "\" not found.\n";
        return;
    }

    if (ctx.students.removeStudent(id, ctx.borrows)) {
        std::cout << "Student \"" << id << "\" removed successfully.\n";
    } else {
        std::cout << "Error: Cannot remove student \"" << id
                  << "\" because they still have active borrowed books.\n";
    }
}

void handleAddBook(AppContext& ctx) {
    std::cout << "\n--- Add New Book ---\n";
    std::string isbn = readText("ISBN: ");
    std::string title = readText("Title: ");
    std::string author = readText("Author: ");
    std::string category = readText("Category: ");

    if (isBlank(isbn) || isBlank(title) || isBlank(author) || isBlank(category)) {
        std::cout << "Error: ISBN, Title, Author, and Category cannot be blank.\n";
        return;
    }

    if (ctx.books.findByISBN(isbn) != nullptr) {
        std::cout << "Error: Book with ISBN \"" << isbn << "\" already exists.\n";
        return;
    }

    int totalCopies = readNonNegativeInt("Total Copies: ");

    Book book;
    book.isbn = isbn;
    book.title = title;
    book.author = author;
    book.category = category;
    book.totalCopies = totalCopies;
    book.availableCopies = totalCopies;

    std::string err;
    if (!validateBook(book, err)) {
        std::cout << "Error: " << err << "\n";
        return;
    }

    if (ctx.books.addBook(book)) {
        BookNode* inserted = ctx.books.findByISBN(isbn);
        if (inserted != nullptr) {
            ctx.bst.insert(inserted);
        }
        std::cout << "Book \"" << isbn << "\" added successfully.\n";
    } else {
        std::cout << "Error: Failed to add book.\n";
    }
}

void handleUpdateBook(AppContext& ctx) {
    std::cout << "\n--- Update Book ---\n";
    std::string isbn = readText("Enter ISBN to update: ");
    if (isBlank(isbn)) {
        std::cout << "Error: ISBN cannot be blank.\n";
        return;
    }

    const BookNode* existing = ctx.books.findByISBN(isbn);
    if (existing == nullptr) {
        std::cout << "Book \"" << isbn << "\" not found.\n";
        return;
    }

    std::cout << "Current details:\n";
    printBookDetails(existing);
    std::cout << "\n";

    std::string newTitle = readText("New Title: ");
    std::string newAuthor = readText("New Author: ");
    std::string newCategory = readText("New Category: ");

    if (isBlank(newTitle) || isBlank(newAuthor) || isBlank(newCategory)) {
        std::cout << "Error: Title, Author, and Category cannot be blank.\n";
        return;
    }

    int borrowed = existing->data.totalCopies - existing->data.availableCopies;
    int newTotal = readNonNegativeInt("New Total Copies: ");
    if (newTotal < borrowed) {
        std::cout << "Error: Total copies cannot be less than currently borrowed copies ("
                  << borrowed << ").\n";
        return;
    }

    Book updated;
    updated.isbn = isbn;
    updated.title = newTitle;
    updated.author = newAuthor;
    updated.category = newCategory;
    updated.totalCopies = newTotal;
    updated.availableCopies = newTotal - borrowed;

    std::string err;
    if (!validateBook(updated, err)) {
        std::cout << "Error: " << err << "\n";
        return;
    }

    if (ctx.books.updateBook(updated)) {
        std::cout << "Book \"" << isbn << "\" updated successfully.\n";
    } else {
        std::cout << "Error: Failed to update book.\n";
    }
}

void handleRemoveBook(AppContext& ctx) {
    std::cout << "\n--- Remove Book ---\n";
    std::string isbn = readText("Enter ISBN to remove: ");
    if (isBlank(isbn)) {
        std::cout << "Error: ISBN cannot be blank.\n";
        return;
    }

    if (ctx.books.findByISBN(isbn) == nullptr) {
        std::cout << "Book \"" << isbn << "\" not found.\n";
        return;
    }

    if (ctx.books.removeBook(isbn, ctx.borrows)) {
        ctx.bst.remove(isbn);
        std::cout << "Book \"" << isbn << "\" removed successfully.\n";
    } else {
        std::cout << "Error: Cannot remove book \"" << isbn
                  << "\" because it still has active borrow records.\n";
    }
}

void handleSearchBooks(const AppContext& ctx) {
    std::cout << "\n--- Search Books ---\n";
    std::cout << "1. Search by ISBN\n";
    std::cout << "2. Search by Title\n";
    std::cout << "3. Search by Author\n";
    std::cout << "0. Cancel\n";

    int choice = readMenuChoice("Choose search method (0-3): ", 0, 3);
    if (choice == 0) {
        return;
    }

    if (choice == 1) {
        std::string isbn = readText("Enter ISBN: ");
        if (isBlank(isbn)) {
            std::cout << "Error: ISBN cannot be blank.\n";
            return;
        }
        const BookNode* node = findBookByISBN(ctx, isbn);
        if (node == nullptr) {
            std::cout << "Book \"" << isbn << "\" not found.\n";
            return;
        }
        std::cout << "\n";
        printBookDetails(node);
    } else if (choice == 2) {
        std::string title = readText("Enter Title keyword: ");
        if (isBlank(title)) {
            std::cout << "Error: Title cannot be blank.\n";
            return;
        }
        std::vector<BookNode*> results = ctx.books.searchByTitle(title);
        std::cout << "\n";
        printBookTable(results);
    } else if (choice == 3) {
        std::string author = readText("Enter Author keyword: ");
        if (isBlank(author)) {
            std::cout << "Error: Author cannot be blank.\n";
            return;
        }
        std::vector<BookNode*> results = ctx.books.searchByAuthor(author);
        std::cout << "\n";
        printBookTable(results);
    }
}

void handleSortBooks(AppContext& ctx) {
    std::cout << "\n--- Sort Books ---\n";
    std::cout << "1. Sort by ISBN\n";
    std::cout << "2. Sort by Title\n";
    std::cout << "3. Sort by Available Copies\n";
    std::cout << "0. Cancel\n";

    int choice = readMenuChoice("Choose sort order (0-3): ", 0, 3);
    if (choice == 0) {
        return;
    }

    if (choice == 1) {
        sortBooksByISBN(ctx.books);
        std::cout << "Books sorted by ISBN.\n\n";
    } else if (choice == 2) {
        sortBooksByTitle(ctx.books);
        std::cout << "Books sorted by Title.\n\n";
    } else if (choice == 3) {
        sortBooksByAvailable(ctx.books);
        std::cout << "Books sorted by Available Copies.\n\n";
    }

    ctx.books.displayAll();
}

void handleCheckAvailability(const AppContext& ctx, const std::string& studentId) {
    std::cout << "\n--- Check Book Availability & Waitlist ---\n";
    std::string isbn = readText("Enter ISBN: ");
    if (isBlank(isbn)) {
        std::cout << "Error: ISBN cannot be blank.\n";
        return;
    }

    const BookNode* node = findBookByISBN(ctx, isbn);
    if (node == nullptr) {
        std::cout << "Book \"" << isbn << "\" not found.\n";
        return;
    }

    ctx.books.displayAvailability(isbn);

    if (studentId.empty()) {
        std::cout << "Waitlist size: " << node->reservations.size() << "\n";
        if (!node->reservations.isEmpty()) {
            node->reservations.display();
        }
    } else {
        int pos = node->reservations.positionOf(studentId);
        if (pos > 0) {
            std::cout << "Your position in waitlist: #" << pos
                      << " (out of " << node->reservations.size() << ")\n";
        } else {
            std::cout << "You are not currently in the waitlist for this book "
                      << "(total waiting: " << node->reservations.size() << ").\n";
        }
    }
}

void handleBorrowBook(AppContext& ctx, const std::string& presetStudentId) {
    std::cout << "\n--- Borrow Book ---\n";
    std::string studentId = presetStudentId;
    if (studentId.empty()) {
        studentId = readText("Enter Student ID: ");
    }
    std::string isbn = readText("Enter Book ISBN: ");

    if (isBlank(studentId) || isBlank(isbn)) {
        std::cout << "Error: Student ID and ISBN cannot be blank.\n";
        return;
    }

    std::string borrowId;
    BorrowResult result = borrowBook(ctx, studentId, isbn, borrowId);

    switch (result) {
        case BorrowResult::OK:
            std::cout << "Borrow successful! Borrow ID: " << borrowId << "\n";
            break;
        case BorrowResult::INVALID_STUDENT:
            std::cout << "Error: Student ID \"" << studentId << "\" not found.\n";
            break;
        case BorrowResult::INVALID_BOOK:
            std::cout << "Error: Book ISBN \"" << isbn << "\" not found.\n";
            break;
        case BorrowResult::NO_COPIES:
            std::cout << "All copies of ISBN \"" << isbn << "\" are currently borrowed.\n";
            if (readYesNo("Would you like to join the reservation waitlist? (y/n): ")) {
                int position = 0;
                if (joinReservationQueue(ctx, studentId, isbn, position)) {
                    std::cout << "Added to waitlist. Queue position: #" << position << "\n";
                } else {
                    std::cout << "Unable to join waitlist (already in queue or invalid request).\n";
                }
            }
            break;
    }
}

void printReturnOutcome(ReturnResult result, const std::string& reservedFor) {
    switch (result) {
        case ReturnResult::RESTOCKED:
            std::cout << "Book returned and restocked successfully.\n";
            break;
        case ReturnResult::RESERVED_FOR_NEXT:
            std::cout << "Book returned and assigned to next student in waitlist: "
                      << reservedFor << "\n";
            break;
        case ReturnResult::NOT_FOUND:
            std::cout << "Error: No matching active borrow record found.\n";
            break;
    }
}

void handleReturnBook(AppContext& ctx, const std::string& presetStudentId) {
    std::cout << "\n--- Return Book ---\n";
    std::cout << "1. Return by Borrow ID\n";
    if (presetStudentId.empty()) {
        std::cout << "2. Return by Student ID & ISBN\n";
    } else {
        std::cout << "2. Return by Book ISBN\n";
    }
    std::cout << "0. Cancel\n";

    int choice = readMenuChoice("Choose return method (0-2): ", 0, 2);
    if (choice == 0) {
        return;
    }

    std::string reservedFor;
    if (choice == 1) {
        std::string borrowId = readText("Enter Borrow ID: ");
        if (isBlank(borrowId)) {
            std::cout << "Error: Borrow ID cannot be blank.\n";
            return;
        }
        ReturnResult result = returnByBorrowId(ctx, borrowId, reservedFor);
        printReturnOutcome(result, reservedFor);
    } else if (choice == 2) {
        std::string studentId = presetStudentId;
        if (studentId.empty()) {
            studentId = readText("Enter Student ID: ");
        }
        std::string isbn = readText("Enter Book ISBN: ");
        if (isBlank(studentId) || isBlank(isbn)) {
            std::cout << "Error: Student ID and ISBN cannot be blank.\n";
            return;
        }
        ReturnResult result = returnByStudentAndIsbn(ctx, studentId, isbn, reservedFor);
        printReturnOutcome(result, reservedFor);
    }
}

void handleViewRecentReturns(const AppContext& ctx) {
    std::cout << "\n--- Recent Returns ---\n";
    if (ctx.recentReturns.isEmpty()) {
        std::cout << "No return records yet.\n";
        return;
    }

    std::string line = readText("Number of recent returns to display (Enter for 5): ");
    int limit = 5;
    if (!line.empty()) {
        if (!isNonNegativeInt(line)) {
            std::cout << "Invalid number. Showing default 5 records.\n";
        } else {
            try {
                int parsed = std::stoi(line);
                if (parsed > 0) {
                    limit = parsed;
                } else {
                    std::cout << "Number must be greater than 0. Showing default 5 records.\n";
                }
            } catch (...) {
                std::cout << "Number out of range. Showing default 5 records.\n";
            }
        }
    }

    ctx.recentReturns.display(limit);
}

void runStudentManagementMenu(AppContext& ctx) {
    while (true) {
        std::cout << "\n========= STUDENT MANAGEMENT =========\n";
        std::cout << "1. Add Student\n";
        std::cout << "2. View All Students\n";
        std::cout << "3. Find Student by ID\n";
        std::cout << "4. Update Student\n";
        std::cout << "5. Remove Student\n";
        std::cout << "0. Back to Librarian Menu\n";
        std::cout << "======================================\n";

        int choice = readMenuChoice("Choose an option (0-5): ", 0, 5);
        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            handleAddStudent(ctx);
        } else if (choice == 2) {
            handleViewAllStudents(ctx);
        } else if (choice == 3) {
            handleFindStudent(ctx);
        } else if (choice == 4) {
            handleUpdateStudent(ctx);
        } else if (choice == 5) {
            handleRemoveStudent(ctx);
        }
        pauseScreen();
    }
}

void runBookManagementMenu(AppContext& ctx) {
    while (true) {
        std::cout << "\n======= BOOK CATALOG MANAGEMENT =======\n";
        std::cout << "1. Add Book\n";
        std::cout << "2. View All Books\n";
        std::cout << "3. Update Book\n";
        std::cout << "4. Remove Book\n";
        std::cout << "5. Search Books\n";
        std::cout << "6. Sort Books\n";
        std::cout << "7. Check Availability & Waitlist\n";
        std::cout << "0. Back to Librarian Menu\n";
        std::cout << "=======================================\n";

        int choice = readMenuChoice("Choose an option (0-7): ", 0, 7);
        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            handleAddBook(ctx);
        } else if (choice == 2) {
            ctx.books.displayAll();
        } else if (choice == 3) {
            handleUpdateBook(ctx);
        } else if (choice == 4) {
            handleRemoveBook(ctx);
        } else if (choice == 5) {
            handleSearchBooks(ctx);
        } else if (choice == 6) {
            handleSortBooks(ctx);
        } else if (choice == 7) {
            handleCheckAvailability(ctx, "");
        }
        pauseScreen();
    }
}

void runBorrowReturnMenu(AppContext& ctx) {
    while (true) {
        std::cout << "\n====== BORROW, RETURN & REPORTS ======\n";
        std::cout << "1. Borrow Book\n";
        std::cout << "2. Return Book\n";
        std::cout << "3. View All Borrow Records\n";
        std::cout << "4. View Active Borrows\n";
        std::cout << "5. View Recent Returns\n";
        std::cout << "0. Back to Librarian Menu\n";
        std::cout << "======================================\n";

        int choice = readMenuChoice("Choose an option (0-5): ", 0, 5);
        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            handleBorrowBook(ctx, "");
        } else if (choice == 2) {
            handleReturnBook(ctx, "");
        } else if (choice == 3) {
            ctx.borrows.displayAll();
        } else if (choice == 4) {
            ctx.borrows.displayActive();
        } else if (choice == 5) {
            handleViewRecentReturns(ctx);
        }
        pauseScreen();
    }
}

void runLibrarianMenu(AppContext& ctx) {
    while (true) {
        std::cout << "\n========== LIBRARIAN MENU ==========\n";
        std::cout << "1. Student Management\n";
        std::cout << "2. Book Catalog Management\n";
        std::cout << "3. Borrow, Return & Reports\n";
        std::cout << "0. Switch Role\n";
        std::cout << "====================================\n";

        int choice = readMenuChoice("Choose an option (0-3): ", 0, 3);
        if (choice == 0) {
            break;
        }
        if (choice == 1) {
            runStudentManagementMenu(ctx);
        } else if (choice == 2) {
            runBookManagementMenu(ctx);
        } else if (choice == 3) {
            runBorrowReturnMenu(ctx);
        }
    }
}

void runStudentMenu(AppContext& ctx, const std::string& studentId) {
    while (true) {
        std::cout << "\n=========== STUDENT MENU (" << studentId << ") ===========\n";
        std::cout << "1. View All Books\n";
        std::cout << "2. Search Books\n";
        std::cout << "3. Sort Books\n";
        std::cout << "4. Check Book Availability & My Waitlist\n";
        std::cout << "5. Borrow / Reserve a Book\n";
        std::cout << "6. Return a Book\n";
        std::cout << "0. Switch Role\n";
        std::cout << "====================================================\n";

        int choice = readMenuChoice("Choose an option (0-6): ", 0, 6);
        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            ctx.books.displayAll();
        } else if (choice == 2) {
            handleSearchBooks(ctx);
        } else if (choice == 3) {
            handleSortBooks(ctx);
        } else if (choice == 4) {
            handleCheckAvailability(ctx, studentId);
        } else if (choice == 5) {
            handleBorrowBook(ctx, studentId);
        } else if (choice == 6) {
            handleReturnBook(ctx, studentId);
        }
        pauseScreen();
    }
}

}

void runMenu(AppContext& ctx) {
    Role currentRole = Role::NONE;

    while (true) {
        if (currentRole == Role::NONE) {
            std::cout << "\n========================================\n";
            std::cout << "   SMART LIBRARY MANAGEMENT SYSTEM\n";
            std::cout << "========================================\n";
            std::cout << "1. Librarian\n";
            std::cout << "2. Student\n";
            std::cout << "0. Save & Exit\n";
            std::cout << "========================================\n";

            int choice = readMenuChoice("Select role (0-2): ", 0, 2);
            if (choice == 0) {
                std::cout << "Saving data and exiting...\n";
                break;
            }
            if (choice == 1) {
                currentRole = Role::LIBRARIAN;
            } else if (choice == 2) {
                currentRole = Role::STUDENT;
            }
        } else if (currentRole == Role::LIBRARIAN) {
            runLibrarianMenu(ctx);
            currentRole = Role::NONE;
        } else if (currentRole == Role::STUDENT) {
            std::string studentId = readText("Enter your Student ID: ");
            if (isBlank(studentId)) {
                std::cout << "Error: Student ID cannot be blank.\n";
                currentRole = Role::NONE;
                continue;
            }
            const StudentNode* student = ctx.students.findById(studentId);
            if (student == nullptr) {
                std::cout << "Error: Student ID \"" << studentId
                          << "\" is not registered. Please contact a librarian.\n";
                currentRole = Role::NONE;
                continue;
            }
            std::cout << "Welcome, " << student->data.fullName << "!\n";
            runStudentMenu(ctx, student->data.studentId);
            currentRole = Role::NONE;
        }
    }
}