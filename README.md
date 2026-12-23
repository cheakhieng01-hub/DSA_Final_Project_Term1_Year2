# Smart Library Management System

Year 2 Term 1 Data Structures and Algorithms group project at CADT (Group 3, Data Science).

## Overview

This is a C++17 library management program with Librarian and Student roles. It includes two interfaces:

- Terminal CLI (`src/main.cpp`): numbered role-based menus built with standard `g++` and no external libraries.
- Desktop GUI (`src/gui_main.cpp`): Dear ImGui + GLFW + OpenGL3 window with passcode login, tabbed Librarian/Student views, and live tables.

Both interfaces run on the same `LibraryEngine` and share the CSV files in `Data/`, so changes made in one appear in the other.

## Team

- Teramoto Ken
- Phin Sophanea
- Vireak Jame
- Lam Chikheang

Instructors: Prof. Hok Tin, Prof. Hok Sochetra

## Features

Librarian:
- Add, view, update, and remove books (books with active borrows cannot be deleted)
- Add, view, find, update, and remove students (students with active borrows cannot be deleted)
- Search books by ISBN, title, or author, and sort the catalog by ISBN, title, or available copies
- Issue borrows, process returns (by Borrow ID or Student ID + ISBN), inspect waitlists, and view active borrows or recent returns

Student:
- Log in with a registered Student ID (`S001` to `S005` in the sample data)
- Browse, search, and sort the catalog
- Borrow available books, return borrowed books, or join a book's waitlist when 0 copies are left
- Check availability and current queue position on any book

When a borrowed book is returned while students are waiting, the program assigns that copy directly to the next valid student in the waitlist.

## Data structures

| Component | Files | Purpose |
| --- | --- | --- |
| Singly Linked List | `BookList`, `StudentList`, `BorrowList` | Store books, students, and borrow records |
| Binary Search Tree | `BookBST` | Look up books by ISBN |
| FIFO Queue | `ReservationQueue` | Per-book reservation waitlist |
| Stack | `ReturnStack` | Track recent returns in the current session |
| Insertion Sort | `CatalogSort` | Sort book nodes by ISBN, title, or available copies without losing queues |
| File I/O | `FileIO` | Load and save CSV files in `Data/` |

## Project layout

```text
.
├── Data/                 # CSV storage (books, students, borrows, reservations)
├── include/
│   ├── models/           # Book, Student, BorrowRecord, ReturnEntry structs
│   ├── structures/       # BookList, StudentList, BorrowList, BookBST, ReservationQueue, ReturnStack
│   ├── services/         # LibraryEngine, CatalogSort, FileIO, Validation
│   └── ui/               # Console menu header
├── src/
│   ├── main.cpp          # Console entry point
│   ├── gui_main.cpp      # Optional Dear ImGui desktop UI
│   ├── structures/       # Data structure implementations
│   ├── services/         # Core logic, sorting, validation, CSV I/O
│   └── ui/               # Console menu implementation
├── third_party/imgui/    # Vendored Dear ImGui source (used only for the GUI build)
└── build_gui.ps1         # Windows MSYS2 build script for the GUI
```

## Build and run

Run these commands from the repository root so the program can find the `Data/` folder.

### Console version (CLI)

Requires `g++` with C++17 support (Windows PowerShell with MSYS2 UCRT64 on `PATH`; on Linux/macOS use `mkdir -p build` and `./build/library`):

```powershell
mkdir build -Force
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/ui/Menu.cpp src/services/*.cpp src/structures/*.cpp -o build/library.exe
.\build\library.exe
```

### Desktop GUI version (Windows / MSYS2 UCRT64)

Requires MSYS2 UCRT64 `g++` and `glfw` (`pacman -S mingw-w64-ucrt-x86_64-glfw`):

```powershell
.\build_gui.ps1
.\build\library_gui.exe
```

Default GUI sign-in passcodes:
- Librarian: `admin123`
- Student: `1234` with a registered Student ID (such as `S001` to `S005`)

## Sample data

`Data/` includes 5 books, 5 students (`S001` to `S005`), 4 borrow records (`B0001` to `B0004`), and 2 waitlist entries on ISBN `9780262033848` (`Introduction to Algorithms`, 0 copies available) so borrowing, returning, and waitlist handoff can be tested right away.
