// =============================================================================
//  Smart Library Management System  -  main.cpp (SKELETON + PARTIAL DRAFT)
//  Data Structures and Algorithms  |  Year 2 Term 1  |  Group 3, DS Department
// =============================================================================
//  Team (3 members):
//    KEN      = Teramoto Ken (Team Lead)
//    KHEANG   = Lam Chikheang
//    PHANEA   = Phin Sophanea
//
//  HOW TO USE THIS FILE
//    - Each member works ONLY inside their own section (marked with big banners).
//    - Every function already has a stub body so the file compiles from day 1.
//      Replace each "TODO" with your real code. Do not rename functions/structs
//      without telling the team, because other sections call them.
//    - Ken merges everything at the end (Section 3).
//
//  BUILD (VS Code terminal):
//      g++ -std=c++17 -Wall -o library main.cpp
//
//  TERMS WE USE:  ISBN (not Book ID) | Borrow (not Loan) | Reservation Queue
//
//  TASK MAP (from the Notion board)
//  ---------------------------------------------------------------------------
//  KHEANG : Book Entity & Data Validation ........ Section 1A   (W4)
//           BookList (SLL) & Catalog Operations .. Section 1B   (W4)
//           Book Reservation Queue (FIFO) ........ Section 1C   (W5)
//           Recent Returns Stack (LIFO) .......... Section 1D   (W5)
//           Catalog Sorting Algorithms ........... Section 1E   (W6)
//  PHANEA : Student Entity & StudentList (SLL) ... Section 2A   (W4)
//           File I/O (CSV Persistence) ........... Section 2B   (W5)
//           Destructors, Guards, Edge Cases ...... Section 2C   (W9)
//  KEN    : Borrow Entity, BorrowList & Engine ... Section 3A   (W5)
//           GUI Screens & Role Navigation ........ Section 3B   (W5)
//           Upgrade Book Lookup to BST ........... Section 3C   (W7)
//           Integration Testing & main() ......... Section 3D   (W10)
//
//  PROGRESS (draft written by Claude at the team's request - READ and TEST it!)
//  ---------------------------------------------------------------------------
//  DONE   KHEANG : 1A Book Entity & Validation, 1B BookList & Catalog Ops
//  DONE   PHANEA : 2A Student Entity & StudentList, helper functions in 2C
//  LEFT   KHEANG : 1C ReservationQueue, 1D ReturnStack, 1E Sorting
//  LEFT   PHANEA : 2B File I/O (CSV), 2C destructors + edge-case hardening
//  LEFT   KEN    : everything in Section 3
//  Please read the finished code, understand it, and be ready to explain it
//  in the demo. Fix anything you think is wrong.
// =============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>
#include <cctype>

using namespace std;

// Forward declarations (so sections can refer to each other's classes)
class BorrowList;
class BookList;
class StudentList;

// Helper functions: written in Section 2C (PHANEA), declared here so that
// earlier sections can already use them.
string trim(const string& s);
bool   isBlank(const string& s);
bool   isNonNegativeInt(const string& s);
string todayDate();
string nowTimestamp();

// =============================================================================
//  SECTION 1  -  KHEANG  (Books, Reservation Queue, Stack, Sorting)
// =============================================================================

// -----------------------------------------------------------------------------
//  1A. Book Entity & Data Validation                       [KHEANG - Week 4]
//  STATUS: DRAFT DONE
// -----------------------------------------------------------------------------
struct Book {
    string isbn;            // unique
    string title;
    string author;
    string category;
    int    totalCopies    = 0;
    int    availableCopies = 0;
};

// ISBN-13 = 13 digits.  ISBN-10 = 9 digits followed by a digit or 'X'.
bool isValidISBN(const string& isbn) {
    if (isbn.size() == 13) {
        for (char c : isbn)
            if (!isdigit((unsigned char)c)) return false;
        return true;
    }
    if (isbn.size() == 10) {
        for (int i = 0; i < 9; i++)
            if (!isdigit((unsigned char)isbn[i])) return false;
        char last = isbn[9];
        return isdigit((unsigned char)last) || last == 'X';
    }
    return false;
}

// Checks every field of a book. On failure, errorMsg tells the user what to fix
// (the GUI can show it in a message box).
bool validateBook(const Book& book, string& errorMsg) {
    if (!isValidISBN(book.isbn)) {
        errorMsg = "ISBN must be 13 digits (or 10 characters for the old format).";
        return false;
    }
    if (isBlank(book.title))    { errorMsg = "Title cannot be empty.";    return false; }
    if (isBlank(book.author))   { errorMsg = "Author cannot be empty.";   return false; }
    if (isBlank(book.category)) { errorMsg = "Category cannot be empty."; return false; }
    if (book.totalCopies < 1)   { errorMsg = "Total copies must be at least 1."; return false; }
    if (book.availableCopies < 0 || book.availableCopies > book.totalCopies) {
        errorMsg = "Available copies must be between 0 and total copies.";
        return false;
    }
    errorMsg = "";
    return true;
}

// Small helpers for the book list (text search and table printing)
string toLowerStr(string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

// Cut long text so table columns stay lined up.
string fitText(const string& s, size_t width) {
    if (s.size() <= width) return s;
    return s.substr(0, width - 2) + "..";
}

// -----------------------------------------------------------------------------
//  1C. Book Reservation Queue (FIFO) & Resolution          [KHEANG - Week 5]
//  (declared here because every BookNode owns one queue)
// -----------------------------------------------------------------------------
struct ReservationNode {
    string studentId;
    string requestTimestamp;
    ReservationNode* next = nullptr;
};

class ReservationQueue {
private:
    ReservationNode* front = nullptr;
    ReservationNode* rear  = nullptr;
    int count = 0;
public:
    ReservationQueue() {}
    ~ReservationQueue() { /* TODO(PHANEA, W9): free all nodes */ }

    // TODO(KHEANG, W5): add student at the rear. Return false if the student is
    //                   already in this queue.
    bool enqueue(const string& studentId, const string& timestamp) { return false; }

    // TODO(KHEANG, W5): remove the first student. Put the id in studentId.
    //                   Return false if the queue is empty.
    bool dequeue(string& studentId) { return false; }

    // TODO(KHEANG, W5)
    bool isEmpty() const { return true; }
    int  size() const { return count; }

    // TODO(KHEANG, W5): 1 = first in line, 0 = not in the queue.
    int  positionOf(const string& studentId) const { return 0; }

    // TODO(KHEANG, W5): print the waiting students (for the librarian screen).
    void display() const {}
};

// -----------------------------------------------------------------------------
//  1B. BookList (Singly Linked List) & Catalog Operations  [KHEANG - Week 4]
//  STATUS: DRAFT DONE  (removeBook is written after BorrowList, see Section 3A)
// -----------------------------------------------------------------------------
struct BookNode {
    Book             data;
    ReservationQueue reservations;   // waiting students for THIS book
    BookNode*        next = nullptr;
};

class BookList {
private:
    BookNode* head = nullptr;
    int count = 0;
public:
    BookList() {}
    ~BookList() { /* TODO(PHANEA, W9): free all nodes */ }

    // Adds a node at the END of the list WITHOUT checking anything.
    // Used by File I/O when loading books.csv (the file is trusted).
    BookNode* appendUnchecked(const Book& book) {
        BookNode* node = new BookNode;
        node->data = book;
        if (head == nullptr) {
            head = node;
        } else {
            BookNode* cur = head;
            while (cur->next != nullptr) cur = cur->next;   // walk to the last node
            cur->next = node;
        }
        count++;
        return node;
    }

    // Register a NEW book. A new book starts with all copies available.
    // Returns false if the data is invalid or the ISBN already exists.
    // (Call validateBook() yourself first if you need the error message.)
    bool addBook(const Book& book) {
        Book b = book;
        b.availableCopies = b.totalCopies;
        string err;
        if (!validateBook(b, err)) return false;
        if (findByISBN(b.isbn) != nullptr) return false;     // ISBN must be unique
        appendUnchecked(b);
        return true;
    }

    // Linear walk through the list. nullptr if not found.
    BookNode* findByISBN(const string& isbn) const {
        for (BookNode* cur = head; cur != nullptr; cur = cur->next)
            if (cur->data.isbn == isbn) return cur;
        return nullptr;
    }

    // Linear search, partial and case-insensitive ("clean" finds "Clean Code").
    vector<BookNode*> searchByTitle(const string& title) const {
        vector<BookNode*> results;
        string key = toLowerStr(trim(title));
        for (BookNode* cur = head; cur != nullptr; cur = cur->next)
            if (toLowerStr(cur->data.title).find(key) != string::npos)
                results.push_back(cur);
        return results;
    }

    vector<BookNode*> searchByAuthor(const string& author) const {
        vector<BookNode*> results;
        string key = toLowerStr(trim(author));
        for (BookNode* cur = head; cur != nullptr; cur = cur->next)
            if (toLowerStr(cur->data.author).find(key) != string::npos)
                results.push_back(cur);
        return results;
    }

    // Change title / author / category / total copies of an existing book.
    // The ISBN is the key, so it cannot change.
    // Copies already borrowed stay borrowed: available = newTotal - borrowed.
    bool updateBook(const Book& book) {
        BookNode* node = findByISBN(book.isbn);
        if (node == nullptr) return false;

        Book check = book;
        check.availableCopies = check.totalCopies;       // only checking the other fields
        string err;
        if (!validateBook(check, err)) return false;

        int borrowed = node->data.totalCopies - node->data.availableCopies;
        if (book.totalCopies < borrowed) return false;    // cannot go below borrowed copies

        node->data.title           = book.title;
        node->data.author          = book.author;
        node->data.category        = book.category;
        node->data.totalCopies     = book.totalCopies;
        node->data.availableCopies = book.totalCopies - borrowed;
        return true;
    }

    // Remove a book. Only allowed when it has NO active borrow records.
    // Written below, after the BorrowList class, because it needs BorrowList.
    // NOTE(KEN): when a book is removed, also remove it from the BST (Week 7).
    bool removeBook(const string& isbn, const BorrowList& borrows);

    // Print all books in a table.
    void displayAll() const {
        cout << left
             << setw(15) << "ISBN" << setw(26) << "Title" << setw(20) << "Author"
             << setw(16) << "Category" << setw(7) << "Total" << "Available" << endl;
        cout << string(91, '-') << endl;
        for (BookNode* cur = head; cur != nullptr; cur = cur->next) {
            const Book& b = cur->data;
            cout << left
                 << setw(15) << b.isbn
                 << setw(26) << fitText(b.title, 25)
                 << setw(20) << fitText(b.author, 19)
                 << setw(16) << fitText(b.category, 15)
                 << setw(7)  << b.totalCopies
                 << b.availableCopies << endl;
        }
        if (head == nullptr) cout << "(no books registered)" << endl;
    }

    // Print total / borrowed / available copies of one book.
    void displayAvailability(const string& isbn) const {
        BookNode* node = findByISBN(isbn);
        if (node == nullptr) { cout << "Book not found." << endl; return; }
        const Book& b = node->data;
        cout << b.title << " (" << b.isbn << ")" << endl;
        cout << "  Total copies    : " << b.totalCopies << endl;
        cout << "  Borrowed copies : " << (b.totalCopies - b.availableCopies) << endl;
        cout << "  Available copies: " << b.availableCopies << endl;
    }

    // Helpers used by other sections (keep these names)
    BookNode* getHead() const { return head; }
    void      setHead(BookNode* h) { head = h; }   // used by sorting & File I/O
    int       size() const { return count; }
    void      setSize(int n) { count = n; }
};

// -----------------------------------------------------------------------------
//  1D. Recent Returns Stack (LIFO)                         [KHEANG - Week 5]
// -----------------------------------------------------------------------------
struct ReturnEntry {
    string borrowId;
    string isbn;
    string studentId;
    string returnDate;
};

struct ReturnNode {
    ReturnEntry data;
    ReturnNode* next = nullptr;
};

class ReturnStack {
private:
    ReturnNode* top = nullptr;
    int count = 0;
public:
    ReturnStack() {}
    ~ReturnStack() { /* TODO(PHANEA, W9): free all nodes */ }

    // TODO(KHEANG, W5): push on every successful return.
    void push(const ReturnEntry& entry) {}

    // TODO(KHEANG, W5): pop the most recent return. false if empty.
    bool pop(ReturnEntry& out) { return false; }

    // TODO(KHEANG, W5): look at the top without removing it.
    bool peek(ReturnEntry& out) const { return false; }

    bool isEmpty() const { return top == nullptr; }
    int  size() const { return count; }

    // TODO(KHEANG, W5): print the last `limit` returns (newest first).
    void display(int limit = 5) const {}
};

// -----------------------------------------------------------------------------
//  1E. Catalog Sorting Algorithms                          [KHEANG - Week 6]
//  Sort the BookList in place (relink nodes or swap data).
// -----------------------------------------------------------------------------
// TODO(KHEANG, W6): sort by ISBN (ascending)
void sortBooksByISBN(BookList& books) {}

// TODO(KHEANG, W6): sort by Title (A-Z)
void sortBooksByTitle(BookList& books) {}

// TODO(KHEANG, W6): sort by Available Copies (high to low)
void sortBooksByAvailable(BookList& books) {}

// =============================================================================
//  SECTION 2  -  PHANEA  (Students, File I/O, Safety)
// =============================================================================

// -----------------------------------------------------------------------------
//  2A. Student Entity & StudentList (Singly Linked List)   [PHANEA - Week 4]
//  STATUS: DRAFT DONE  (removeStudent is written after BorrowList, Section 3A)
// -----------------------------------------------------------------------------
struct Student {
    string studentId;       // unique
    string fullName;
    string major;
};

struct StudentNode {
    Student      data;
    StudentNode* next = nullptr;
};

// Checks every field of a student; errorMsg says what to fix.
bool validateStudent(const Student& student, string& errorMsg) {
    if (isBlank(student.studentId)) { errorMsg = "Student ID cannot be empty."; return false; }
    if (isBlank(student.fullName))  { errorMsg = "Full name cannot be empty.";  return false; }
    if (isBlank(student.major))     { errorMsg = "Major cannot be empty.";      return false; }
    errorMsg = "";
    return true;
}

class StudentList {
private:
    StudentNode* head = nullptr;
    int count = 0;
public:
    StudentList() {}
    ~StudentList() { /* TODO(PHANEA, W9): free all nodes */ }

    // Adds a node at the END of the list WITHOUT checking anything.
    // Used by File I/O when loading students.csv.
    StudentNode* appendUnchecked(const Student& student) {
        StudentNode* node = new StudentNode;
        node->data = student;
        if (head == nullptr) {
            head = node;
        } else {
            StudentNode* cur = head;
            while (cur->next != nullptr) cur = cur->next;
            cur->next = node;
        }
        count++;
        return node;
    }

    // Register a student. False if data is invalid or the Student ID exists.
    bool addStudent(const Student& student) {
        string err;
        if (!validateStudent(student, err)) return false;
        if (findById(student.studentId) != nullptr) return false;   // ID must be unique
        appendUnchecked(student);
        return true;
    }

    // nullptr if not found.
    StudentNode* findById(const string& studentId) const {
        for (StudentNode* cur = head; cur != nullptr; cur = cur->next)
            if (cur->data.studentId == studentId) return cur;
        return nullptr;
    }

    // Change the name / major of an existing student (the ID cannot change).
    bool updateStudent(const Student& student) {
        StudentNode* node = findById(student.studentId);
        if (node == nullptr) return false;
        string err;
        if (!validateStudent(student, err)) return false;
        node->data.fullName = student.fullName;
        node->data.major    = student.major;
        return true;
    }

    // Remove a student. Only allowed when they have NO active borrow records.
    // Written below, after the BorrowList class, because it needs BorrowList.
    bool removeStudent(const string& studentId, const BorrowList& borrows);

    // Print all students in a table.
    void displayAll() const {
        cout << left << setw(14) << "Student ID" << setw(28) << "Full Name"
             << "Major" << endl;
        cout << string(70, '-') << endl;
        for (StudentNode* cur = head; cur != nullptr; cur = cur->next)
            cout << left << setw(14) << cur->data.studentId
                 << setw(28) << fitText(cur->data.fullName, 27)
                 << cur->data.major << endl;
        if (head == nullptr) cout << "(no students registered)" << endl;
    }

    // Helpers used by other sections (keep these names)
    StudentNode* getHead() const { return head; }
    void         setHead(StudentNode* h) { head = h; }
    int          size() const { return count; }
    void         setSize(int n) { count = n; }
};

// -----------------------------------------------------------------------------
//  2C (part). Input guards used by every section             [PHANEA - Week 9]
//  STATUS: helper functions below are DONE. STILL TO DO by PHANEA: destructors
//  for every list/queue/stack/tree, and edge-case hardening (Week 9).
// -----------------------------------------------------------------------------
// Remove spaces / tabs / newlines at both ends.
string trim(const string& s) {
    size_t first = 0;
    while (first < s.size() && isspace((unsigned char)s[first])) first++;
    size_t last = s.size();
    while (last > first && isspace((unsigned char)s[last - 1])) last--;
    return s.substr(first, last - first);
}

// True if the text is empty or only spaces.
bool isBlank(const string& s) {
    return trim(s).empty();
}

// True if the text is a whole number >= 0 (for copy counts typed in the GUI).
// Limited to 9 digits so it always fits in an int.
bool isNonNegativeInt(const string& s) {
    string t = trim(s);
    if (t.empty() || t.size() > 9) return false;
    for (char c : t)
        if (!isdigit((unsigned char)c)) return false;
    return true;
}

// Today as "YYYY-MM-DD". Used for the borrow date and the return date.
string todayDate() {
    time_t now = time(nullptr);
    char buf[16];
    strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
    return string(buf);
}

// Now as "YYYY-MM-DD HH:MM". Used as the reservation request timestamp.
string nowTimestamp() {
    time_t now = time(nullptr);
    char buf[24];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", localtime(&now));
    return string(buf);
}

// -----------------------------------------------------------------------------
//  Forward use: BorrowList is defined in Section 3A (KEN). File I/O needs it,
//  so the loaders for borrow records are declared after Section 3A below.
// -----------------------------------------------------------------------------

// =============================================================================
//  SECTION 3  -  KEN  (Borrow/Return, GUI, BST, Integration)
// =============================================================================

// -----------------------------------------------------------------------------
//  3A. Borrow Entity, BorrowList (SLL) & Borrow/Return Engine   [KEN - Week 5]
// -----------------------------------------------------------------------------
struct BorrowRecord {
    string borrowId;        // unique
    string studentId;
    string isbn;
    string borrowDate;
    string returnDate;      // empty while still borrowed
    string status;          // "Borrowed" or "Returned"
};

struct BorrowNode {
    BorrowRecord data;
    BorrowNode*  next = nullptr;
};

class BorrowList {
private:
    BorrowNode* head = nullptr;
    int count = 0;
    int nextNumber = 1;      // used by generateBorrowId()
public:
    BorrowList() {}
    ~BorrowList() { /* TODO(PHANEA, W9): free all nodes */ }

    // TODO(KEN, W5): make "B0001", "B0002", ... (must be unique)
    string generateBorrowId() { return ""; }

    // TODO(KEN, W5): append a new record at the end of the list.
    void addRecord(const BorrowRecord& record) {}

    // TODO(KEN, W5): nullptr if not found.
    BorrowNode* findById(const string& borrowId) const { return nullptr; }

    // TODO(KEN, W5): find the ACTIVE ("Borrowed") record for this student + ISBN.
    BorrowNode* findActive(const string& studentId, const string& isbn) const { return nullptr; }

    // TODO(KEN, W5): used by BookList::removeBook / StudentList::removeStudent
    bool hasActiveForBook(const string& isbn) const { return false; }
    bool hasActiveForStudent(const string& studentId) const { return false; }

    // TODO(KEN, W5): print all records / only active ones (librarian reports).
    void displayAll() const {}
    void displayActive() const {}

    // Helpers used by other sections (keep these names)
    BorrowNode* getHead() const { return head; }
    void        setHead(BorrowNode* h) { head = h; }
    int         size() const { return count; }
    void        setSize(int n) { count = n; }
    void        setNextNumber(int n) { nextNumber = n; }   // File I/O sets this after loading
};

// -----------------------------------------------------------------------------
//  Functions that needed BorrowList, so they are written here.
//  (They belong to BookList [KHEANG] and StudentList [PHANEA].)
//  They only work properly once KEN finishes hasActiveForBook / hasActiveForStudent.
// -----------------------------------------------------------------------------
bool BookList::removeBook(const string& isbn, const BorrowList& borrows) {
    if (borrows.hasActiveForBook(isbn)) return false;   // someone still has a copy
    BookNode* prev = nullptr;
    BookNode* cur  = head;
    while (cur != nullptr && cur->data.isbn != isbn) {   // find the node
        prev = cur;
        cur  = cur->next;
    }
    if (cur == nullptr) return false;                    // not found
    if (prev == nullptr) head = cur->next;               // removing the first node
    else                 prev->next = cur->next;
    delete cur;
    count--;
    return true;
}

bool StudentList::removeStudent(const string& studentId, const BorrowList& borrows) {
    if (borrows.hasActiveForStudent(studentId)) return false;   // still has a book
    StudentNode* prev = nullptr;
    StudentNode* cur  = head;
    while (cur != nullptr && cur->data.studentId != studentId) {
        prev = cur;
        cur  = cur->next;
    }
    if (cur == nullptr) return false;
    if (prev == nullptr) head = cur->next;
    else                 prev->next = cur->next;
    delete cur;
    count--;
    return true;
}

// -----------------------------------------------------------------------------
//  2B. File I/O (CSV Persistence)                          [PHANEA - Week 5]
//  (placed here because it needs BorrowList. Files: books.csv, students.csv,
//   borrows.csv, reservations.csv)
// -----------------------------------------------------------------------------
// TODO(PHANEA, W5): split one CSV line into fields (handle commas inside quotes).
vector<string> splitCSV(const string& line) { return {}; }

// TIP: loaders should use BookList::appendUnchecked / StudentList::appendUnchecked
//      (they add a node without re-checking, and keep availableCopies from the file).
// TODO(PHANEA, W5): each loader returns false if the file cannot be read.
//                   A missing file on first run should NOT crash the program.
bool loadBooks(BookList& books, const string& path)               { return false; }
bool loadStudents(StudentList& students, const string& path)      { return false; }
bool loadBorrows(BorrowList& borrows, const string& path)         { return false; }
bool loadReservations(BookList& books, const string& path)        { return false; }

// TODO(PHANEA, W5): each saver returns false if the file cannot be written.
bool saveBooks(const BookList& books, const string& path)         { return false; }
bool saveStudents(const StudentList& students, const string& path){ return false; }
bool saveBorrows(const BorrowList& borrows, const string& path)   { return false; }
bool saveReservations(const BookList& books, const string& path)  { return false; }

// -----------------------------------------------------------------------------
//  3C. Upgrade Book Lookup to BST                          [KEN - Week 7]
//  Search a book by ISBN in O(log n) on average. Nodes point to the BookNode
//  that already lives in the BookList (do not copy the book).
// -----------------------------------------------------------------------------
struct BSTNode {
    string    isbn;
    BookNode* book  = nullptr;
    BSTNode*  left  = nullptr;
    BSTNode*  right = nullptr;
};

class BookBST {
private:
    BSTNode* root = nullptr;
public:
    BookBST() {}
    ~BookBST() { /* TODO(PHANEA, W9): free all nodes */ }

    // TODO(KEN, W7)
    void insert(BookNode* book) {}

    // TODO(KEN, W7): nullptr if not found.
    BookNode* search(const string& isbn) const { return nullptr; }

    // TODO(KEN, W7): needed when a book is removed.
    bool remove(const string& isbn) { return false; }

    // TODO(KEN, W7): build the tree from the whole BookList after loading CSV.
    void rebuildFrom(const BookList& books) {}

    // TODO(KEN, W7)
    void clear() {}
};

// -----------------------------------------------------------------------------
//  All program data in one place, so the engine and the GUI can share it.
// -----------------------------------------------------------------------------
struct AppContext {
    BookList     books;
    StudentList  students;
    BorrowList   borrows;
    ReturnStack  recentReturns;
    BookBST      bst;            // fast lookup by ISBN (Week 7)
};

// -----------------------------------------------------------------------------
//  3A (continued). Borrow / Return Engine                       [KEN - Week 5]
//  Follows the logic-flow chart in the proposal (Section 8).
// -----------------------------------------------------------------------------
enum class BorrowResult {
    OK,
    INVALID_STUDENT,     // Student ID not found
    INVALID_BOOK,        // ISBN not found
    NO_COPIES            // GUI should now offer the reservation queue
};

enum class ReturnResult {
    RESTOCKED,           // no one waiting: available copies + 1
    RESERVED_FOR_NEXT,   // someone was waiting: copy held for them
    NOT_FOUND            // no active borrow record
};

// TODO(KEN, W5):
//   1. Check student and book exist.   2. If availableCopies > 0:
//   decrease by 1, make Borrow ID, record today's date, Status = "Borrowed",
//   add to ctx.borrows.   3. Otherwise return NO_COPIES.
BorrowResult borrowBook(AppContext& ctx, const string& studentId,
                        const string& isbn, string& outBorrowId) {
    return BorrowResult::INVALID_STUDENT;
}

// TODO(KEN, W5): put the student in the book's reservation queue.
bool joinReservationQueue(AppContext& ctx, const string& studentId,
                          const string& isbn, int& outPosition) {
    outPosition = 0;
    return false;
}

// TODO(KEN, W5):
//   1. Find the active record.  2. Status = "Returned", set return date.
//   3. If the book's queue is not empty: dequeue first student -> RESERVED_FOR_NEXT
//      (set reservedFor).  Else availableCopies + 1 -> RESTOCKED.
//   4. Push a ReturnEntry onto ctx.recentReturns.
ReturnResult returnByBorrowId(AppContext& ctx, const string& borrowId,
                              string& reservedFor) {
    return ReturnResult::NOT_FOUND;
}

ReturnResult returnByStudentAndIsbn(AppContext& ctx, const string& studentId,
                                    const string& isbn, string& reservedFor) {
    return ReturnResult::NOT_FOUND;
}

// -----------------------------------------------------------------------------
//  3B. GUI Screens & Role Navigation                            [KEN - Week 5]
//  Screens planned in the proposal (Section 9):
//    Main Window (role select) | Librarian Dashboard | Manage Books |
//    Borrow / Return | Student Window
//  Every button should call the functions above/below, not touch the lists
//  directly. Choose the GUI library as a team first (Qt, SFML, Dear ImGui ...).
// -----------------------------------------------------------------------------
enum class Role { NONE, LIBRARIAN, STUDENT };

// TODO(KEN, W5): open the GUI and run until the user closes the program.
//                Replace this stub with the real GUI event loop.
void runGui(AppContext& ctx) {
    cout << "[GUI not implemented yet]" << endl;
}

// =============================================================================
//  3D. Integration Testing & main()                            [KEN - Week 10]
// =============================================================================
int main() {
    AppContext ctx;

    // 1. Load records when the program starts (Phanea's File I/O)
    loadBooks(ctx.books, "books.csv");
    loadStudents(ctx.students, "students.csv");
    loadBorrows(ctx.borrows, "borrows.csv");
    loadReservations(ctx.books, "reservations.csv");
    ctx.bst.rebuildFrom(ctx.books);              // Week 7

    // 2. Run the GUI
    runGui(ctx);

    // 3. Save records before the program closes
    saveBooks(ctx.books, "books.csv");
    saveStudents(ctx.students, "students.csv");
    saveBorrows(ctx.borrows, "borrows.csv");
    saveReservations(ctx.books, "reservations.csv");

    return 0;
}