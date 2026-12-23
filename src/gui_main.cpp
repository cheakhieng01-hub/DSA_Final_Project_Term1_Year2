#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include <GLFW/glfw3.h>
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include "services/CatalogSort.h"
#include "services/FileIO.h"
#include "services/LibraryEngine.h"
#include "services/Validation.h"

static const char* LIBRARIAN_PASSCODE = "admin123";
static const char* STUDENT_PASSCODE = "1234";

enum class ScreenMode {
    ROLE_SELECT,
    LIBRARIAN,
    STUDENT
};

struct GuiState {
    ScreenMode screen = ScreenMode::ROLE_SELECT;
    std::string activeStudentId;
    std::string activeStudentName;
    std::string dataDir = "Data";

    ImFont* fontRegular = nullptr;
    ImFont* fontHeading = nullptr;
    ImFont* fontTitle = nullptr;

    std::string statusText;
    bool statusIsError = false;

    char librarianPass[64] = "";
    char loginStudentId[64] = "";
    char loginStudentPass[64] = "";

    int bookSearchMode = 0;
    char bookSearchQuery[128] = "";
    std::string selectedBookIsbn;

    char bookIsbn[64] = "";
    char bookTitle[128] = "";
    char bookAuthor[128] = "";
    char bookCategory[64] = "";
    int bookTotalCopies = 1;
    int bookAvailableCopies = 1;

    char stuId[64] = "";
    char stuName[128] = "";
    char stuMajor[64] = "";

    char borrowStudentId[64] = "";
    char borrowIsbn[64] = "";
    bool showJoinWaitlistPrompt = false;
    std::string waitlistPromptStudentId;
    std::string waitlistPromptIsbn;

    char returnBorrowId[64] = "";
    char returnStudentId[64] = "";
    char returnIsbn[64] = "";
    bool showOnlyActiveBorrows = false;
};

static void setStatus(GuiState& state, const std::string& msg, bool isError = false) {
    state.statusText = msg;
    state.statusIsError = isError;
}

static void copyToBuf(char* dst, size_t dstSize, const std::string& src) {
    std::strncpy(dst, src.c_str(), dstSize - 1);
    dst[dstSize - 1] = '\0';
}

static std::string resolveDataDir() {
    if (std::filesystem::exists("Data/books.csv")) {
        return "Data";
    }
    if (std::filesystem::exists("../Data/books.csv")) {
        return "../Data";
    }
    return "Data";
}

static BookNode* findBook(const AppContext& ctx, const std::string& isbn) {
    BookNode* node = ctx.bst.search(isbn);
    if (node == nullptr) {
        node = ctx.books.findByISBN(isbn);
    }
    return node;
}

static void saveAllData(const AppContext& ctx, GuiState& state) {
    bool ok = true;
    ok = saveBooks(ctx.books, state.dataDir + "/books.csv") && ok;
    ok = saveStudents(ctx.students, state.dataDir + "/students.csv") && ok;
    ok = saveBorrows(ctx.borrows, state.dataDir + "/borrows.csv") && ok;
    ok = saveReservations(ctx.books, state.dataDir + "/reservations.csv") && ok;
    if (ok) {
        setStatus(state, "All changes saved to Data/*.csv.");
    } else {
        setStatus(state, "Warning: One or more CSV files failed to save.", true);
    }
}

static std::vector<BookNode*> getFilteredBooks(const AppContext& ctx, const GuiState& state) {
    std::string q = trim(state.bookSearchQuery);
    if (q.empty()) {
        std::vector<BookNode*> all;
        for (BookNode* cur = ctx.books.getHead(); cur != nullptr; cur = cur->next) {
            all.push_back(cur);
        }
        return all;
    }

    if (state.bookSearchMode == 0) {
        std::vector<BookNode*> res;
        BookNode* exact = findBook(ctx, q);
        if (exact != nullptr) {
            res.push_back(exact);
        }
        return res;
    }
    if (state.bookSearchMode == 1) {
        return ctx.books.searchByTitle(q);
    }
    return ctx.books.searchByAuthor(q);
}

static void drawSectionHeader(const GuiState& state, const char* title) {
    if (state.fontHeading != nullptr) ImGui::PushFont(state.fontHeading);
    ImGui::TextColored(ImVec4(0.95f, 0.96f, 0.99f, 1.0f), "%s", title);
    if (state.fontHeading != nullptr) ImGui::PopFont();
    ImGui::Separator();
    ImGui::Spacing();
}

static void drawCenteredText(const std::string& text, ImFont* font = nullptr, bool disabled = false) {
    if (font != nullptr) {
        ImGui::PushFont(font);
    }
    float avail = ImGui::GetContentRegionAvail().x;
    float textW = ImGui::CalcTextSize(text.c_str()).x;
    if (textW < avail) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (avail - textW) * 0.5f);
    }
    if (disabled) {
        ImGui::TextDisabled("%s", text.c_str());
    } else {
        ImGui::TextUnformatted(text.c_str());
    }
    if (font != nullptr) {
        ImGui::PopFont();
    }
}

static void clearStatus(GuiState& state) {
    state.statusText.clear();
    state.statusIsError = false;
}

static void drawStatusBanner(const GuiState& state, bool centered = false) {
    if (state.statusText.empty()) {
        return;
    }
    ImVec4 color = state.statusIsError ? ImVec4(0.97f, 0.45f, 0.45f, 1.0f)
                                       : ImVec4(0.68f, 0.78f, 0.90f, 1.0f);
    if (centered) {
        float avail = ImGui::GetContentRegionAvail().x;
        float textW = ImGui::CalcTextSize(state.statusText.c_str()).x;
        if (textW < avail) {
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (avail - textW) * 0.5f);
        }
    }
    ImGui::TextColored(color, "%s", state.statusText.c_str());
}

static bool greenButton(const char* label, const ImVec2& size = ImVec2(0, 0)) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.13f, 0.55f, 0.30f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.17f, 0.66f, 0.37f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.10f, 0.46f, 0.25f, 1.0f));
    bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
}

static bool amberButton(const char* label, const ImVec2& size = ImVec2(0, 0)) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.71f, 0.43f, 0.08f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.83f, 0.52f, 0.12f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.60f, 0.36f, 0.06f, 1.0f));
    bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
}

static bool redButton(const char* label, const ImVec2& size = ImVec2(0, 0)) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.74f, 0.21f, 0.22f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.86f, 0.27f, 0.28f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.62f, 0.17f, 0.18f, 1.0f));
    bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
}

static bool neutralButton(const char* label, const ImVec2& size = ImVec2(0, 0)) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.24f, 0.27f, 0.33f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.32f, 0.36f, 0.43f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.20f, 0.23f, 0.28f, 1.0f));
    bool clicked = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return clicked;
}

static void applyTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 0.0f;
    style.ChildRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.GrabRounding = 6.0f;
    style.TabRounding = 6.0f;
    style.FrameBorderSize = 1.0f;
    style.WindowPadding = ImVec2(22.0f, 16.0f);
    style.FramePadding = ImVec2(12.0f, 7.0f);
    style.ItemSpacing = ImVec2(10.0f, 9.0f);
    style.CellPadding = ImVec2(10.0f, 7.0f);
    style.ScrollbarSize = 14.0f;

    ImVec4* c = style.Colors;
    c[ImGuiCol_WindowBg] = ImVec4(0.07f, 0.08f, 0.10f, 1.0f);
    c[ImGuiCol_ChildBg] = ImVec4(0.11f, 0.13f, 0.16f, 1.0f);
    c[ImGuiCol_PopupBg] = ImVec4(0.13f, 0.15f, 0.19f, 1.0f);
    c[ImGuiCol_Border] = ImVec4(0.23f, 0.27f, 0.33f, 1.0f);
    c[ImGuiCol_FrameBg] = ImVec4(0.15f, 0.18f, 0.22f, 1.0f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.19f, 0.22f, 0.28f, 1.0f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.22f, 0.26f, 0.33f, 1.0f);
    c[ImGuiCol_Button] = ImVec4(0.21f, 0.45f, 0.85f, 1.0f);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.27f, 0.53f, 0.95f, 1.0f);
    c[ImGuiCol_ButtonActive] = ImVec4(0.17f, 0.38f, 0.74f, 1.0f);
    c[ImGuiCol_Header] = ImVec4(0.21f, 0.45f, 0.85f, 0.45f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.27f, 0.53f, 0.95f, 0.65f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.21f, 0.45f, 0.85f, 0.85f);
    c[ImGuiCol_Tab] = ImVec4(0.14f, 0.16f, 0.21f, 1.0f);
    c[ImGuiCol_TabHovered] = ImVec4(0.25f, 0.50f, 0.90f, 1.0f);
    c[ImGuiCol_TabSelected] = ImVec4(0.21f, 0.45f, 0.85f, 1.0f);
    c[ImGuiCol_TableHeaderBg] = ImVec4(0.16f, 0.19f, 0.24f, 1.0f);
    c[ImGuiCol_TableRowBg] = ImVec4(0.09f, 0.11f, 0.14f, 1.0f);
    c[ImGuiCol_TableRowBgAlt] = ImVec4(0.12f, 0.14f, 0.18f, 1.0f);
    c[ImGuiCol_Text] = ImVec4(0.94f, 0.96f, 0.99f, 1.0f);
    c[ImGuiCol_TextDisabled] = ImVec4(0.57f, 0.63f, 0.71f, 1.0f);
}

static void drawRoleSelect(AppContext& ctx, GuiState& state, GLFWwindow* window) {
    ImVec2 avail = ImGui::GetContentRegionAvail();
    float cardW = 460.0f;
    float cardH = 440.0f;
    float startX = (avail.x - cardW) * 0.5f;
    float startY = (avail.y - cardH) * 0.5f;
    if (startX < 0.0f) startX = 0.0f;
    if (startY < 0.0f) startY = 0.0f;

    ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPosX() + startX, ImGui::GetCursorPosY() + startY));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(32.0f, 28.0f));
    ImGui::BeginChild("RoleCard", ImVec2(cardW, cardH), ImGuiChildFlags_Borders,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

    drawCenteredText("Smart Library System", state.fontTitle);
    ImGui::Spacing();
    std::string stats = "Books: " + std::to_string(ctx.books.size()) +
                        "   |   Students: " + std::to_string(ctx.students.size()) +
                        "   |   Borrows: " + std::to_string(ctx.borrows.size());
    drawCenteredText(stats, nullptr, true);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    float innerW = ImGui::GetContentRegionAvail().x;
    if (ImGui::BeginTabBar("LoginRoleTabs")) {
        if (ImGui::BeginTabItem("  Librarian  ")) {
            ImGui::Spacing();
            ImGui::TextDisabled("Librarian Passcode");
            ImGui::SetNextItemWidth(innerW);
            bool submitLib = ImGui::InputTextWithHint("##lib_pass", "Enter passcode",
                                                      state.librarianPass, sizeof(state.librarianPass),
                                                      ImGuiInputTextFlags_Password | ImGuiInputTextFlags_EnterReturnsTrue);
            ImGui::Spacing();
            if (ImGui::Button("Sign In as Librarian", ImVec2(innerW, 44.0f)) || submitLib) {
                if (std::string(state.librarianPass) == LIBRARIAN_PASSCODE) {
                    state.screen = ScreenMode::LIBRARIAN;
                    state.activeStudentId.clear();
                    state.activeStudentName.clear();
                    state.librarianPass[0] = '\0';
                    clearStatus(state);
                } else {
                    setStatus(state, "Incorrect librarian passcode.", true);
                }
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("  Student  ")) {
            ImGui::Spacing();
            ImGui::TextDisabled("Student ID");
            ImGui::SetNextItemWidth(innerW);
            ImGui::InputTextWithHint("##login_stu_id", "e.g. S001", state.loginStudentId, sizeof(state.loginStudentId));

            ImGui::TextDisabled("Student Passcode");
            ImGui::SetNextItemWidth(innerW);
            bool submitStu = ImGui::InputTextWithHint("##login_stu_pass", "Enter passcode",
                                                      state.loginStudentPass, sizeof(state.loginStudentPass),
                                                      ImGuiInputTextFlags_Password | ImGuiInputTextFlags_EnterReturnsTrue);
            ImGui::Spacing();
            if (ImGui::Button("Sign In as Student", ImVec2(innerW, 44.0f)) || submitStu) {
                std::string id = trim(state.loginStudentId);
                if (isBlank(id)) {
                    setStatus(state, "Student ID cannot be blank.", true);
                } else if (std::string(state.loginStudentPass) != STUDENT_PASSCODE) {
                    setStatus(state, "Incorrect student passcode.", true);
                } else {
                    StudentNode* student = ctx.students.findById(id);
                    if (student == nullptr) {
                        setStatus(state, "Student ID \"" + id + "\" is not registered.", true);
                    } else {
                        state.activeStudentId = student->data.studentId;
                        state.activeStudentName = student->data.fullName;
                        state.loginStudentPass[0] = '\0';
                        state.screen = ScreenMode::STUDENT;
                        clearStatus(state);
                    }
                }
            }
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::Spacing();
    drawStatusBanner(state, true);

    ImGui::SetCursorPosY(cardH - 64.0f);
    if (neutralButton("Save & Exit", ImVec2(innerW, 38.0f))) {
        saveAllData(ctx, state);
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    ImGui::EndChild();
    ImGui::PopStyleVar();
}

static void drawBooksTab(AppContext& ctx, GuiState& state) {
    ImGui::Spacing();
    ImGui::SetNextItemWidth(150);
    const char* modes[] = {"ISBN (BST)", "Title", "Author"};
    ImGui::Combo("##search_mode", &state.bookSearchMode, modes, 3);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##search_query", "Search books...", state.bookSearchQuery, sizeof(state.bookSearchQuery));
    ImGui::SameLine();
    if (neutralButton("Clear")) {
        state.bookSearchQuery[0] = '\0';
    }
    ImGui::SameLine();
    if (ImGui::Button("Sort ISBN")) {
        sortBooksByISBN(ctx.books);
        setStatus(state, "Books sorted by ISBN.");
    }
    ImGui::SameLine();
    if (ImGui::Button("Sort Title")) {
        sortBooksByTitle(ctx.books);
        setStatus(state, "Books sorted by Title.");
    }
    ImGui::SameLine();
    if (ImGui::Button("Sort Avail")) {
        sortBooksByAvailable(ctx.books);
        setStatus(state, "Books sorted by Available Copies.");
    }

    ImGui::Spacing();
    std::vector<BookNode*> rows = getFilteredBooks(ctx, state);
    float formH = 315.0f;
    float tableH = ImGui::GetContentRegionAvail().y - formH - 18.0f;
    if (tableH < 160.0f) tableH = 160.0f;

    ImGuiTableFlags tableFlags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                                 ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable;
    if (ImGui::BeginTable("BooksTable", 7, tableFlags, ImVec2(0, tableH))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ISBN", ImGuiTableColumnFlags_WidthFixed, 145.0f);
        ImGui::TableSetupColumn("Title");
        ImGui::TableSetupColumn("Author");
        ImGui::TableSetupColumn("Category", ImGuiTableColumnFlags_WidthFixed, 130.0f);
        ImGui::TableSetupColumn("Avail / Total", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableSetupColumn("Waitlist", ImGuiTableColumnFlags_WidthFixed, 80.0f);
        ImGui::TableSetupColumn("Action", ImGuiTableColumnFlags_WidthFixed, 85.0f);
        ImGui::TableHeadersRow();

        for (BookNode* node : rows) {
            ImGui::TableNextRow();
            ImGui::PushID(node->data.isbn.c_str());

            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(node->data.isbn.c_str());
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(node->data.title.c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(node->data.author.c_str());
            ImGui::TableSetColumnIndex(3);
            ImGui::TextUnformatted(node->data.category.c_str());
            ImGui::TableSetColumnIndex(4);
            ImGui::Text("%d / %d", node->data.availableCopies, node->data.totalCopies);
            ImGui::TableSetColumnIndex(5);
            ImGui::Text("%d", node->reservations.size());
            ImGui::TableSetColumnIndex(6);
            if (ImGui::SmallButton("Select")) {
                state.selectedBookIsbn = node->data.isbn;
                copyToBuf(state.bookIsbn, sizeof(state.bookIsbn), node->data.isbn);
                copyToBuf(state.bookTitle, sizeof(state.bookTitle), node->data.title);
                copyToBuf(state.bookAuthor, sizeof(state.bookAuthor), node->data.author);
                copyToBuf(state.bookCategory, sizeof(state.bookCategory), node->data.category);
                state.bookTotalCopies = node->data.totalCopies;
                state.bookAvailableCopies = node->data.availableCopies;
            }

            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    ImGui::Spacing();
    float leftW = (ImGui::GetContentRegionAvail().x - 12.0f) * 0.65f;
    float rightW = ImGui::GetContentRegionAvail().x - leftW - 12.0f;

    ImGui::BeginChild("BookFormPanel", ImVec2(leftW, formH), ImGuiChildFlags_Borders,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    drawSectionHeader(state, "Book Details");

    if (ImGui::BeginTable("BookFormGrid", 2, ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoPadOuterX)) {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextDisabled("ISBN");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##book_isbn", "e.g. 9780131103627", state.bookIsbn, sizeof(state.bookIsbn));

        ImGui::TableSetColumnIndex(1);
        ImGui::TextDisabled("Category");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##book_cat", "e.g. Computer Science", state.bookCategory, sizeof(state.bookCategory));

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextDisabled("Title");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##book_title", "e.g. Clean Code", state.bookTitle, sizeof(state.bookTitle));

        ImGui::TableSetColumnIndex(1);
        ImGui::TextDisabled("Author");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##book_author", "e.g. Robert C. Martin", state.bookAuthor, sizeof(state.bookAuthor));

        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImGui::SetNextItemWidth(130);
    ImGui::InputInt("Total Copies", &state.bookTotalCopies);
    if (state.bookTotalCopies < 1) state.bookTotalCopies = 1;
    ImGui::SameLine(0, 20);
    ImGui::TextDisabled("Available: %d (auto)", state.bookAvailableCopies);

    ImGui::SameLine(0, 24);
    if (greenButton("Add Book", ImVec2(115, 0))) {
        Book b;
        b.isbn = trim(state.bookIsbn);
        b.title = trim(state.bookTitle);
        b.author = trim(state.bookAuthor);
        b.category = trim(state.bookCategory);
        b.totalCopies = state.bookTotalCopies;
        b.availableCopies = state.bookTotalCopies;
        std::string err;
        if (!validateBook(b, err)) {
            setStatus(state, err, true);
        } else if (ctx.books.findByISBN(b.isbn) != nullptr) {
            setStatus(state, "Book with ISBN \"" + b.isbn + "\" already exists.", true);
        } else if (ctx.books.addBook(b)) {
            BookNode* inserted = ctx.books.findByISBN(b.isbn);
            if (inserted != nullptr) {
                ctx.bst.insert(inserted);
            }
            state.bookAvailableCopies = b.availableCopies;
            setStatus(state, "Added book \"" + b.isbn + "\".");
        } else {
            setStatus(state, "Failed to add book.", true);
        }
    }
    ImGui::SameLine();
    if (amberButton("Update", ImVec2(95, 0))) {
        Book b;
        b.isbn = trim(state.bookIsbn);
        b.title = trim(state.bookTitle);
        b.author = trim(state.bookAuthor);
        b.category = trim(state.bookCategory);
        b.totalCopies = state.bookTotalCopies;
        b.availableCopies = state.bookTotalCopies;
        std::string err;
        BookNode* existing = ctx.books.findByISBN(b.isbn);
        if (existing == nullptr) {
            setStatus(state, "Book \"" + b.isbn + "\" not found.", true);
        } else if (!validateBook(b, err)) {
            setStatus(state, err, true);
        } else if (ctx.books.updateBook(b)) {
            state.bookAvailableCopies = existing->data.availableCopies;
            setStatus(state, "Updated book \"" + b.isbn + "\".");
        } else {
            int borrowed = existing->data.totalCopies - existing->data.availableCopies;
            setStatus(state, "Total copies cannot be less than borrowed copies (" + std::to_string(borrowed) + ").", true);
        }
    }
    ImGui::SameLine();
    if (redButton("Remove", ImVec2(95, 0))) {
        std::string isbn = trim(state.bookIsbn);
        if (isBlank(isbn)) {
            setStatus(state, "Enter or select an ISBN to remove.", true);
        } else if (ctx.books.findByISBN(isbn) == nullptr) {
            setStatus(state, "Book \"" + isbn + "\" not found.", true);
        } else if (ctx.books.removeBook(isbn, ctx.borrows)) {
            ctx.bst.remove(isbn);
            if (state.selectedBookIsbn == isbn) {
                state.selectedBookIsbn.clear();
            }
            setStatus(state, "Removed book \"" + isbn + "\".");
        } else {
            setStatus(state, "Cannot remove \"" + isbn + "\": active borrow records exist.", true);
        }
    }
    ImGui::EndChild();

    ImGui::SameLine();
    ImGui::BeginChild("WaitlistPanel", ImVec2(rightW, formH), ImGuiChildFlags_Borders);
    drawSectionHeader(state, "Selected Book Waitlist");
    if (state.selectedBookIsbn.empty()) {
        ImGui::TextDisabled("Click 'Select' on any book above to view its waitlist.");
    } else {
        BookNode* sel = findBook(ctx, state.selectedBookIsbn);
        if (sel == nullptr) {
            ImGui::TextDisabled("Selected book no longer exists.");
        } else {
            ImGui::Text("ISBN: %s", sel->data.isbn.c_str());
            ImGui::TextWrapped("Title: %s", sel->data.title.c_str());
            ImGui::TextDisabled("Students waiting: %d", sel->reservations.size());
            ImGui::Spacing();
            int pos = 1;
            for (const ReservationNode* r = sel->reservations.getFront(); r != nullptr; r = r->next) {
                ImGui::BulletText("#%d  %s  (%s)", pos++, r->studentId.c_str(), r->requestTimestamp.c_str());
            }
            if (pos == 1) {
                ImGui::TextDisabled("No students in queue.");
            }
        }
    }
    ImGui::EndChild();
}

static void drawStudentsTab(AppContext& ctx, GuiState& state) {
    ImGui::Spacing();
    float formH = 225.0f;
    float tableH = ImGui::GetContentRegionAvail().y - formH - 18.0f;
    if (tableH < 160.0f) tableH = 160.0f;

    ImGuiTableFlags tableFlags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                                 ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable;
    if (ImGui::BeginTable("StudentsTable", 4, tableFlags, ImVec2(0, tableH))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Student ID", ImGuiTableColumnFlags_WidthFixed, 160.0f);
        ImGui::TableSetupColumn("Full Name");
        ImGui::TableSetupColumn("Major");
        ImGui::TableSetupColumn("Action", ImGuiTableColumnFlags_WidthFixed, 90.0f);
        ImGui::TableHeadersRow();

        for (StudentNode* cur = ctx.students.getHead(); cur != nullptr; cur = cur->next) {
            ImGui::TableNextRow();
            ImGui::PushID(cur->data.studentId.c_str());

            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(cur->data.studentId.c_str());
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(cur->data.fullName.c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(cur->data.major.c_str());
            ImGui::TableSetColumnIndex(3);
            if (ImGui::SmallButton("Select")) {
                copyToBuf(state.stuId, sizeof(state.stuId), cur->data.studentId);
                copyToBuf(state.stuName, sizeof(state.stuName), cur->data.fullName);
                copyToBuf(state.stuMajor, sizeof(state.stuMajor), cur->data.major);
            }

            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImGui::BeginChild("StudentFormPanel", ImVec2(0, formH), ImGuiChildFlags_Borders,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    drawSectionHeader(state, "Student Details");

    if (ImGui::BeginTable("StudentFormGrid", 3, ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoPadOuterX)) {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextDisabled("Student ID");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##stu_id", "e.g. S001", state.stuId, sizeof(state.stuId));

        ImGui::TableSetColumnIndex(1);
        ImGui::TextDisabled("Full Name");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##stu_name", "e.g. Sok Dara", state.stuName, sizeof(state.stuName));

        ImGui::TableSetColumnIndex(2);
        ImGui::TextDisabled("Major");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##stu_major", "e.g. Computer Science", state.stuMajor, sizeof(state.stuMajor));

        ImGui::EndTable();
    }

    ImGui::Spacing();
    if (greenButton("Add Student", ImVec2(130, 0))) {
        Student s;
        s.studentId = trim(state.stuId);
        s.fullName = trim(state.stuName);
        s.major = trim(state.stuMajor);
        if (isBlank(s.studentId) || isBlank(s.fullName) || isBlank(s.major)) {
            setStatus(state, "Student ID, Full Name, and Major cannot be blank.", true);
        } else if (ctx.students.findById(s.studentId) != nullptr) {
            setStatus(state, "Student ID \"" + s.studentId + "\" already exists.", true);
        } else if (ctx.students.addStudent(s)) {
            setStatus(state, "Added student \"" + s.studentId + "\".");
        } else {
            setStatus(state, "Failed to add student.", true);
        }
    }
    ImGui::SameLine();
    if (amberButton("Update Student", ImVec2(145, 0))) {
        Student s;
        s.studentId = trim(state.stuId);
        s.fullName = trim(state.stuName);
        s.major = trim(state.stuMajor);
        if (isBlank(s.studentId) || isBlank(s.fullName) || isBlank(s.major)) {
            setStatus(state, "All student fields are required.", true);
        } else if (ctx.students.updateStudent(s)) {
            setStatus(state, "Updated student \"" + s.studentId + "\".");
        } else {
            setStatus(state, "Student \"" + s.studentId + "\" not found.", true);
        }
    }
    ImGui::SameLine();
    if (redButton("Remove Student", ImVec2(145, 0))) {
        std::string id = trim(state.stuId);
        if (isBlank(id)) {
            setStatus(state, "Enter or select a Student ID to remove.", true);
        } else if (ctx.students.findById(id) == nullptr) {
            setStatus(state, "Student \"" + id + "\" not found.", true);
        } else if (ctx.students.removeStudent(id, ctx.borrows)) {
            setStatus(state, "Removed student \"" + id + "\".");
        } else {
            setStatus(state, "Cannot remove \"" + id + "\": student has active borrows.", true);
        }
    }
    ImGui::SameLine();
    if (neutralButton("Clear Form", ImVec2(110, 0))) {
        state.stuId[0] = '\0';
        state.stuName[0] = '\0';
        state.stuMajor[0] = '\0';
    }
    ImGui::EndChild();
}

static void drawBorrowReturnTab(AppContext& ctx, GuiState& state) {
    ImGui::Spacing();
    float halfW = (ImGui::GetContentRegionAvail().x - 12.0f) * 0.5f;
    float boxH = 235.0f;

    ImGui::BeginChild("BorrowBox", ImVec2(halfW, boxH), ImGuiChildFlags_Borders,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    drawSectionHeader(state, "Borrow Book");

    if (ImGui::BeginTable("BorrowGrid", 2, ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoPadOuterX)) {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextDisabled("Student ID");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##brw_sid", "e.g. S001", state.borrowStudentId, sizeof(state.borrowStudentId));

        ImGui::TableSetColumnIndex(1);
        ImGui::TextDisabled("Book ISBN");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputTextWithHint("##brw_isbn", "e.g. 9780131103627", state.borrowIsbn, sizeof(state.borrowIsbn));
        ImGui::EndTable();
    }

    ImGui::Spacing();
    if (greenButton("Borrow Book", ImVec2(140, 36))) {
        std::string sid = trim(state.borrowStudentId);
        std::string isbn = trim(state.borrowIsbn);
        state.showJoinWaitlistPrompt = false;
        if (isBlank(sid) || isBlank(isbn)) {
            setStatus(state, "Student ID and ISBN cannot be blank.", true);
        } else {
            std::string borrowId;
            BorrowResult res = borrowBook(ctx, sid, isbn, borrowId);
            if (res == BorrowResult::OK) {
                setStatus(state, "Borrowed successfully! Borrow ID: " + borrowId);
            } else if (res == BorrowResult::INVALID_STUDENT) {
                setStatus(state, "Student ID \"" + sid + "\" not found.", true);
            } else if (res == BorrowResult::INVALID_BOOK) {
                setStatus(state, "Book ISBN \"" + isbn + "\" not found.", true);
            } else if (res == BorrowResult::NO_COPIES) {
                state.showJoinWaitlistPrompt = true;
                state.waitlistPromptStudentId = sid;
                state.waitlistPromptIsbn = isbn;
                setStatus(state, "No copies available for \"" + isbn + "\". Click Join Waitlist.", true);
            }
        }
    }
    if (state.showJoinWaitlistPrompt) {
        ImGui::SameLine();
        if (amberButton("Join Waitlist", ImVec2(140, 36))) {
            int pos = 0;
            if (joinReservationQueue(ctx, state.waitlistPromptStudentId, state.waitlistPromptIsbn, pos)) {
                setStatus(state, "Joined waitlist at position #" + std::to_string(pos) + ".");
            } else {
                setStatus(state, "Unable to join waitlist (already queued or invalid).", true);
            }
            state.showJoinWaitlistPrompt = false;
        }
    }
    ImGui::EndChild();

    ImGui::SameLine();
    ImGui::BeginChild("ReturnBox", ImVec2(halfW, boxH), ImGuiChildFlags_Borders,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    drawSectionHeader(state, "Return Book");

    float btnW = 165.0f;
    float inputW = ImGui::GetContentRegionAvail().x - btnW - 10.0f;
    ImGui::TextDisabled("Return by Borrow ID");
    ImGui::SetNextItemWidth(inputW);
    ImGui::InputTextWithHint("##ret_bid", "e.g. B0001", state.returnBorrowId, sizeof(state.returnBorrowId));
    ImGui::SameLine();
    if (ImGui::Button("Return by ID", ImVec2(btnW, 0))) {
        std::string bid = trim(state.returnBorrowId);
        if (isBlank(bid)) {
            setStatus(state, "Borrow ID cannot be blank.", true);
        } else {
            std::string reservedFor;
            ReturnResult res = returnByBorrowId(ctx, bid, reservedFor);
            if (res == ReturnResult::RESTOCKED) {
                setStatus(state, "Book returned and restocked.");
            } else if (res == ReturnResult::RESERVED_FOR_NEXT) {
                setStatus(state, "Returned and assigned to next waitlisted student: " + reservedFor);
            } else {
                setStatus(state, "No active borrow record found for \"" + bid + "\".", true);
            }
        }
    }

    ImGui::TextDisabled("Return by Student ID & ISBN");
    float halfIn = (inputW - 10.0f) * 0.5f;
    ImGui::SetNextItemWidth(halfIn);
    ImGui::InputTextWithHint("##ret_sid", "e.g. S001", state.returnStudentId, sizeof(state.returnStudentId));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(halfIn);
    ImGui::InputTextWithHint("##ret_isbn", "e.g. 9780131103627", state.returnIsbn, sizeof(state.returnIsbn));
    ImGui::SameLine();
    if (ImGui::Button("Return by Student", ImVec2(btnW, 0))) {
        std::string sid = trim(state.returnStudentId);
        std::string isbn = trim(state.returnIsbn);
        if (isBlank(sid) || isBlank(isbn)) {
            setStatus(state, "Student ID and ISBN cannot be blank.", true);
        } else {
            std::string reservedFor;
            ReturnResult res = returnByStudentAndIsbn(ctx, sid, isbn, reservedFor);
            if (res == ReturnResult::RESTOCKED) {
                setStatus(state, "Book returned and restocked.");
            } else if (res == ReturnResult::RESERVED_FOR_NEXT) {
                setStatus(state, "Returned and assigned to next waitlisted student: " + reservedFor);
            } else {
                setStatus(state, "No matching active borrow found.", true);
            }
        }
    }
    ImGui::EndChild();

    ImGui::Spacing();
    ImGui::Checkbox("Show only active borrows", &state.showOnlyActiveBorrows);

    float returnsH = 120.0f;
    float tableH = ImGui::GetContentRegionAvail().y - returnsH - 14.0f;
    if (tableH < 140.0f) tableH = 140.0f;

    ImGuiTableFlags tableFlags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                                 ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable;
    if (ImGui::BeginTable("BorrowsTable", 6, tableFlags, ImVec2(0, tableH))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Borrow ID", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableSetupColumn("Student ID", ImGuiTableColumnFlags_WidthFixed, 120.0f);
        ImGui::TableSetupColumn("ISBN", ImGuiTableColumnFlags_WidthFixed, 145.0f);
        ImGui::TableSetupColumn("Borrow Date");
        ImGui::TableSetupColumn("Return Date");
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableHeadersRow();

        for (BorrowNode* cur = ctx.borrows.getHead(); cur != nullptr; cur = cur->next) {
            if (state.showOnlyActiveBorrows && cur->data.status != "Borrowed") {
                continue;
            }
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(cur->data.borrowId.c_str());
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(cur->data.studentId.c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(cur->data.isbn.c_str());
            ImGui::TableSetColumnIndex(3);
            ImGui::TextUnformatted(cur->data.borrowDate.c_str());
            ImGui::TableSetColumnIndex(4);
            ImGui::TextUnformatted(cur->data.returnDate.empty() ? "-" : cur->data.returnDate.c_str());
            ImGui::TableSetColumnIndex(5);
            ImGui::TextUnformatted(cur->data.status.c_str());
        }
        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImGui::BeginChild("RecentReturnsPanel", ImVec2(0, returnsH), ImGuiChildFlags_Borders);
    std::string stackTitle = "Recent Returns (" + std::to_string(ctx.recentReturns.size()) + ")";
    drawSectionHeader(state, stackTitle.c_str());
    if (ctx.recentReturns.isEmpty()) {
        ImGui::TextDisabled("No returns recorded in this session yet.");
    } else {
        int shown = 0;
        for (const ReturnNode* cur = ctx.recentReturns.getTop(); cur != nullptr && shown < 5; cur = cur->next) {
            ImGui::BulletText("%s  |  ISBN: %s  |  Student: %s  |  Date: %s",
                              cur->data.borrowId.c_str(),
                              cur->data.isbn.c_str(),
                              cur->data.studentId.c_str(),
                              cur->data.returnDate.c_str());
            shown++;
        }
    }
    ImGui::EndChild();
}

static void drawStudentDashboard(AppContext& ctx, GuiState& state) {
    if (ImGui::BeginTabBar("StudentTabs")) {
        if (ImGui::BeginTabItem("Catalog & Borrow")) {
            ImGui::Spacing();
            ImGui::SetNextItemWidth(150);
            const char* modes[] = {"ISBN (BST)", "Title", "Author"};
            ImGui::Combo("##stu_search_mode", &state.bookSearchMode, modes, 3);
            ImGui::SameLine();
            ImGui::SetNextItemWidth(280);
            ImGui::InputTextWithHint("##stu_search_query", "Search books...", state.bookSearchQuery, sizeof(state.bookSearchQuery));
            ImGui::SameLine();
            if (neutralButton("Clear##stu")) {
                state.bookSearchQuery[0] = '\0';
            }
            ImGui::SameLine();
            if (ImGui::Button("Sort ISBN##stu")) {
                sortBooksByISBN(ctx.books);
            }
            ImGui::SameLine();
            if (ImGui::Button("Sort Title##stu")) {
                sortBooksByTitle(ctx.books);
            }
            ImGui::SameLine();
            if (ImGui::Button("Sort Avail##stu")) {
                sortBooksByAvailable(ctx.books);
            }

            ImGui::Spacing();
            std::vector<BookNode*> rows = getFilteredBooks(ctx, state);
            ImGuiTableFlags tableFlags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                                         ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable;
            if (ImGui::BeginTable("StudentBooksTable", 7, tableFlags, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
                ImGui::TableSetupScrollFreeze(0, 1);
                ImGui::TableSetupColumn("ISBN", ImGuiTableColumnFlags_WidthFixed, 145.0f);
                ImGui::TableSetupColumn("Title");
                ImGui::TableSetupColumn("Author");
                ImGui::TableSetupColumn("Category", ImGuiTableColumnFlags_WidthFixed, 130.0f);
                ImGui::TableSetupColumn("Avail / Total", ImGuiTableColumnFlags_WidthFixed, 110.0f);
                ImGui::TableSetupColumn("My Waitlist", ImGuiTableColumnFlags_WidthFixed, 115.0f);
                ImGui::TableSetupColumn("Action", ImGuiTableColumnFlags_WidthFixed, 130.0f);
                ImGui::TableHeadersRow();

                for (BookNode* node : rows) {
                    ImGui::TableNextRow();
                    ImGui::PushID(node->data.isbn.c_str());

                    ImGui::TableSetColumnIndex(0);
                    ImGui::TextUnformatted(node->data.isbn.c_str());
                    ImGui::TableSetColumnIndex(1);
                    ImGui::TextUnformatted(node->data.title.c_str());
                    ImGui::TableSetColumnIndex(2);
                    ImGui::TextUnformatted(node->data.author.c_str());
                    ImGui::TableSetColumnIndex(3);
                    ImGui::TextUnformatted(node->data.category.c_str());
                    ImGui::TableSetColumnIndex(4);
                    ImGui::Text("%d / %d", node->data.availableCopies, node->data.totalCopies);
                    ImGui::TableSetColumnIndex(5);
                    int pos = node->reservations.positionOf(state.activeStudentId);
                    if (pos > 0) {
                        ImGui::Text("#%d of %d", pos, node->reservations.size());
                    } else {
                        ImGui::TextDisabled("- (%d)", node->reservations.size());
                    }
                    ImGui::TableSetColumnIndex(6);
                    if (node->data.availableCopies > 0) {
                        if (ImGui::SmallButton("Borrow")) {
                            std::string bid;
                            BorrowResult res = borrowBook(ctx, state.activeStudentId, node->data.isbn, bid);
                            if (res == BorrowResult::OK) {
                                setStatus(state, "Borrowed \"" + node->data.title + "\" (ID: " + bid + ").");
                            } else {
                                setStatus(state, "Could not borrow this book.", true);
                            }
                        }
                    } else {
                        if (pos > 0) {
                            ImGui::TextDisabled("Queued");
                        } else if (ImGui::SmallButton("Join Waitlist")) {
                            int newPos = 0;
                            if (joinReservationQueue(ctx, state.activeStudentId, node->data.isbn, newPos)) {
                                setStatus(state, "Joined waitlist at position #" + std::to_string(newPos) + ".");
                            } else {
                                setStatus(state, "Unable to join waitlist.", true);
                            }
                        }
                    }

                    ImGui::PopID();
                }
                ImGui::EndTable();
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("My Borrows & Return")) {
            ImGui::Spacing();
            ImGuiTableFlags tableFlags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                                         ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable;
            if (ImGui::BeginTable("MyBorrowsTable", 6, tableFlags, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
                ImGui::TableSetupScrollFreeze(0, 1);
                ImGui::TableSetupColumn("Borrow ID", ImGuiTableColumnFlags_WidthFixed, 115.0f);
                ImGui::TableSetupColumn("ISBN", ImGuiTableColumnFlags_WidthFixed, 145.0f);
                ImGui::TableSetupColumn("Borrow Date");
                ImGui::TableSetupColumn("Return Date");
                ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed, 115.0f);
                ImGui::TableSetupColumn("Action", ImGuiTableColumnFlags_WidthFixed, 100.0f);
                ImGui::TableHeadersRow();

                for (BorrowNode* cur = ctx.borrows.getHead(); cur != nullptr; cur = cur->next) {
                    if (cur->data.studentId != state.activeStudentId) {
                        continue;
                    }
                    ImGui::TableNextRow();
                    ImGui::PushID(cur->data.borrowId.c_str());

                    ImGui::TableSetColumnIndex(0);
                    ImGui::TextUnformatted(cur->data.borrowId.c_str());
                    ImGui::TableSetColumnIndex(1);
                    ImGui::TextUnformatted(cur->data.isbn.c_str());
                    ImGui::TableSetColumnIndex(2);
                    ImGui::TextUnformatted(cur->data.borrowDate.c_str());
                    ImGui::TableSetColumnIndex(3);
                    ImGui::TextUnformatted(cur->data.returnDate.empty() ? "-" : cur->data.returnDate.c_str());
                    ImGui::TableSetColumnIndex(4);
                    ImGui::TextUnformatted(cur->data.status.c_str());
                    ImGui::TableSetColumnIndex(5);
                    if (cur->data.status == "Borrowed") {
                        if (ImGui::SmallButton("Return")) {
                            std::string reservedFor;
                            ReturnResult res = returnByBorrowId(ctx, cur->data.borrowId, reservedFor);
                            if (res == ReturnResult::RESTOCKED) {
                                setStatus(state, "Returned book " + cur->data.isbn + ".");
                            } else if (res == ReturnResult::RESERVED_FOR_NEXT) {
                                setStatus(state, "Returned and reserved for next student: " + reservedFor);
                            } else {
                                setStatus(state, "Failed to return borrow record.", true);
                            }
                        }
                    } else {
                        ImGui::TextDisabled("-");
                    }

                    ImGui::PopID();
                }
                ImGui::EndTable();
            }
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
}

int main() {
    std::string dataDir = resolveDataDir();
    AppContext ctx;
    loadBooks(ctx.books, dataDir + "/books.csv");
    loadStudents(ctx.students, dataDir + "/students.csv");
    loadBorrows(ctx.borrows, dataDir + "/borrows.csv");
    loadReservations(ctx.books, dataDir + "/reservations.csv");
    ctx.bst.rebuildFrom(ctx.books);

    if (!glfwInit()) {
        return 1;
    }

    const char* glslVersion = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow* window = glfwCreateWindow(1220, 800, "Smart Library Management System", nullptr, nullptr);
    if (window == nullptr) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;

    GuiState state;
    state.dataDir = dataDir;

    if (std::filesystem::exists("C:/Windows/Fonts/segoeui.ttf")) {
        state.fontRegular = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeui.ttf", 19.0f);
    }
    if (std::filesystem::exists("C:/Windows/Fonts/segoeuib.ttf")) {
        state.fontHeading = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeuib.ttf", 20.0f);
        state.fontTitle = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeuib.ttf", 28.0f);
    } else if (state.fontRegular != nullptr) {
        state.fontHeading = state.fontRegular;
        state.fontTitle = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeui.ttf", 28.0f);
    }

    applyTheme();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glslVersion);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        const ImGuiViewport* vp = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(vp->Pos);
        ImGui::SetNextWindowSize(vp->Size);

        ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                                 ImGuiWindowFlags_NoBringToFrontOnFocus |
                                 ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

        ImGui::Begin("MainWorkspace", nullptr, flags);

        if (state.screen == ScreenMode::ROLE_SELECT) {
            drawRoleSelect(ctx, state, window);
        } else {
            if (state.fontTitle != nullptr) ImGui::PushFont(state.fontTitle);
            if (state.screen == ScreenMode::LIBRARIAN) {
                ImGui::Text("Smart Library  —  Librarian");
            } else {
                ImGui::Text("Smart Library  —  %s (%s)",
                            state.activeStudentName.c_str(), state.activeStudentId.c_str());
            }
            if (state.fontTitle != nullptr) ImGui::PopFont();

            float buttonsW = 260.0f;
            float rightX = ImGui::GetWindowWidth() - buttonsW - ImGui::GetStyle().WindowPadding.x;
            if (rightX > ImGui::GetCursorPosX()) {
                ImGui::SameLine(rightX);
            } else {
                ImGui::SameLine();
            }
            if (greenButton("Save Now", ImVec2(125, 36))) {
                saveAllData(ctx, state);
            }
            ImGui::SameLine();
            if (neutralButton("Main Menu", ImVec2(125, 36))) {
                state.screen = ScreenMode::ROLE_SELECT;
                state.showJoinWaitlistPrompt = false;
                clearStatus(state);
            }

            ImGui::Separator();
            if (!state.statusText.empty()) {
                drawStatusBanner(state);
            }
            ImGui::Spacing();

            if (state.screen == ScreenMode::LIBRARIAN) {
                if (ImGui::BeginTabBar("LibrarianTabs")) {
                    if (ImGui::BeginTabItem("Books")) {
                        drawBooksTab(ctx, state);
                        ImGui::EndTabItem();
                    }
                    if (ImGui::BeginTabItem("Students")) {
                        drawStudentsTab(ctx, state);
                        ImGui::EndTabItem();
                    }
                    if (ImGui::BeginTabItem("Borrow & Return")) {
                        drawBorrowReturnTab(ctx, state);
                        ImGui::EndTabItem();
                    }
                    ImGui::EndTabBar();
                }
            } else {
                drawStudentDashboard(ctx, state);
            }
        }

        ImGui::End();

        ImGui::Render();
        int displayW = 0;
        int displayH = 0;
        glfwGetFramebufferSize(window, &displayW, &displayH);
        glViewport(0, 0, displayW, displayH);
        glClearColor(0.07f, 0.08f, 0.10f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    saveBooks(ctx.books, dataDir + "/books.csv");
    saveStudents(ctx.students, dataDir + "/students.csv");
    saveBorrows(ctx.borrows, dataDir + "/borrows.csv");
    saveReservations(ctx.books, dataDir + "/reservations.csv");

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
