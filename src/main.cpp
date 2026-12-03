#include "services/FileIO.h"
#include "services/LibraryEngine.h"
#include "ui/Menu.h"

int main() {
    AppContext ctx;

    loadBooks(ctx.books, "Data/books.csv");
    loadStudents(ctx.students, "Data/students.csv");
    loadBorrows(ctx.borrows, "Data/borrows.csv");
    loadReservations(ctx.books, "Data/reservations.csv");
    ctx.bst.rebuildFrom(ctx.books);

    runMenu(ctx);

    saveBooks(ctx.books, "Data/books.csv");
    saveStudents(ctx.students, "Data/students.csv");
    saveBorrows(ctx.borrows, "Data/borrows.csv");
    saveReservations(ctx.books, "Data/reservations.csv");

    return 0;
}
