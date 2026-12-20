#include "structures/BookBST.h"

namespace {

void freeBSTNodes(BSTNode* node) {
    if (node == nullptr) {
        return;
    }
    freeBSTNodes(node->left);
    freeBSTNodes(node->right);
    delete node;
}

}  // namespace

BookBST::BookBST() {}

BookBST::~BookBST() {
    freeBSTNodes(root);
    root = nullptr;
}

void BookBST::insert(BookNode* book) {
    (void)book;
}

BookNode* BookBST::search(const std::string& isbn) const {
    (void)isbn;
    return nullptr;
}

bool BookBST::remove(const std::string& isbn) {
    (void)isbn;
    return false;
}

void BookBST::rebuildFrom(const BookList& books) {
    (void)books;
}

void BookBST::clear() {}