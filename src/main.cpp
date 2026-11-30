// =============================================================================
//  Smart Library Management System  -  main.cpp (SKELETON)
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
// =============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>

using namespace std;

// Forward declarations (so sections can refer to each other's classes)
class BorrowList;
class BookList;
class StudentList;

// =============================================================================
//  SECTION 1  -  KHEANG  (Books, Reservation Queue, Stack, Sorting)
// =============================================================================

// -----------------------------------------------------------------------------
//  1A. Book Entity & Data Validation                       [KHEANG - Week 4]
// -----------------------------------------------------------------------------
struct Book {
    string isbn;            // unique
    string title;
    string author;
    string category;
    int    totalCopies    = 0;
    int    availableCopies = 0;
};

// TODO(KHEANG, W4): check ISBN format (e.g. only digits, 10 or 13 characters)
bool isValidISBN(const string& isbn) {
    return false;
}

// TODO(KHEANG, W4): check all fields (not empty, copies >= 0, available <= total).
//                   Put a readable message in errorMsg when it returns false.
bool validateBook(const Book& book, string& errorMsg) {
    errorMsg = "validateBook not implemented";
    return false;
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

    // TODO(KHEANG, W4): validate, reject duplicate ISBN, then insert.
    bool addBook(const Book& book) { return false; }

    // TODO(KHEANG, W4): find by ISBN (linear walk). nullptr if not found.
    BookNode* findByISBN(const string& isbn) const { return nullptr; }

    // TODO(KHEANG, W4): linear search (partial, case-insensitive match is nice).
    vector<BookNode*> searchByTitle(const string& title) const { return {}; }
    vector<BookNode*> searchByAuthor(const string& author) const { return {}; }

    // TODO(KHEANG, W4): replace the details of an existing book.
    bool updateBook(const Book& book) { return false; }

    // TODO(KHEANG, W4): remove only if the book has NO active borrow records.
    //                   Ask Ken's BorrowList::hasActiveForBook(isbn).
    bool removeBook(const string& isbn, const BorrowList& borrows) { return false; }

    // TODO(KHEANG, W4): print all books in a formatted table.
    void displayAll() const {}

    // TODO(KHEANG, W4): print total / borrowed / available copies of one book.
    void displayAvailability(const string& isbn) const {}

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

class StudentList {
private:
    StudentNode* head = nullptr;
    int count = 0;
public:
    StudentList() {}
    ~StudentList() { /* TODO(PHANEA, W9): free all nodes */ }

    // TODO(PHANEA, W4): validate, reject duplicate Student ID, then insert.
    bool addStudent(const Student& student) { return false; }

    // TODO(PHANEA, W4): nullptr if not found.
    StudentNode* findById(const string& studentId) const { return nullptr; }

    // TODO(PHANEA, W4)
    bool updateStudent(const Student& student) { return false; }

    // TODO(PHANEA, W4): remove only if the student has NO active borrow records.
    //                   Ask Ken's BorrowList::hasActiveForStudent(id).
    bool removeStudent(const string& studentId, const BorrowList& borrows) { return false; }

    // TODO(PHANEA, W4): print all students in a formatted table.
    void displayAll() const {}

    // Helpers used by other sections (keep these names)
    StudentNode* getHead() const { return head; }
    void         setHead(StudentNode* h) { head = h; }
    int          size() const { return count; }
    void         setSize(int n) { count = n; }
};

// -----------------------------------------------------------------------------
//  2C (part). Input guards used by every section             [PHANEA - Week 9]
//  Stubs exist now so others can call them; PHANEA makes them solid.
// -----------------------------------------------------------------------------
// TODO(PHANEA, W9): remove spaces at both ends
string trim(const string& s) { return s; }

// TODO(PHANEA, W9): true if empty or only spaces
bool isBlank(const string& s) { return s.empty(); }

// TODO(PHANEA, W9): true if s is a whole number >= 0 (for copy counts)
bool isNonNegativeInt(const string& s) { return false; }

// TODO(PHANEA, W9): "YYYY-MM-DD" for today (use <ctime>). Used for borrow/return date.
string todayDate() { return "0000-00-00"; }

// TODO(PHANEA, W9): "YYYY-MM-DD HH:MM" now. Used for reservation timestamp.
string nowTimestamp() { return "0000-00-00 00:00"; }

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
//  2B. File I/O (CSV Persistence)                          [PHANEA - Week 5]
//  (placed here because it needs BorrowList. Files: books.csv, students.csv,
//   borrows.csv, reservations.csv)
// -----------------------------------------------------------------------------
// TODO(PHANEA, W5): split one CSV line into fields (handle commas inside quotes).
vector<string> splitCSV(const string& line) { return {}; }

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
