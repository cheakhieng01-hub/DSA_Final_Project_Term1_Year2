#include "structures/BookBST.h"

namespace {

void freeNodes(BSTNode* node) {
    if (node == nullptr) return;
    freeNodes(node->left);
    freeNodes(node->right);
    delete node;
}

BSTNode* removeNode(BSTNode* node, const std::string& isbn, bool& removed) {
    if (node == nullptr) return nullptr;

    if (isbn < node->isbn) {
        node->left = removeNode(node->left, isbn, removed);
    } else if (isbn > node->isbn) {
        node->right = removeNode(node->right, isbn, removed);
    } else {
        removed = true;
        if (node->left == nullptr) {
            BSTNode* right = node->right;
            delete node;
            return right;
        }
        if (node->right == nullptr) {
            BSTNode* left = node->left;
            delete node;
            return left;
        }

        // Replace with in-order successor (smallest key in right subtree)
        BSTNode* succ = node->right;
        while (succ->left != nullptr) {
            succ = succ->left;
        }
        node->isbn = succ->isbn;
        node->book = succ->book;
        bool dummy = false;
        node->right = removeNode(node->right, succ->isbn, dummy);
    }
    return node;
}

}

BookBST::BookBST() {}

BookBST::~BookBST() {
    clear();
}

void BookBST::insert(BookNode* book) {
    if (book == nullptr) return;

    const std::string& key = book->data.isbn;
    if (root == nullptr) {
        root = new BSTNode{key, book, nullptr, nullptr};
        return;
    }

    BSTNode* cur = root;
    while (true) {
        if (key == cur->isbn) {
            cur->book = book;
            return;
        }
        if (key < cur->isbn) {
            if (cur->left == nullptr) {
                cur->left = new BSTNode{key, book, nullptr, nullptr};
                return;
            }
            cur = cur->left;
        } else {
            if (cur->right == nullptr) {
                cur->right = new BSTNode{key, book, nullptr, nullptr};
                return;
            }
            cur = cur->right;
        }
    }
}

BookNode* BookBST::search(const std::string& isbn) const {
    BSTNode* cur = root;
    while (cur != nullptr) {
        if (isbn == cur->isbn) return cur->book;
        cur = (isbn < cur->isbn) ? cur->left : cur->right;
    }
    return nullptr;
}

bool BookBST::remove(const std::string& isbn) {
    bool removed = false;
    root = removeNode(root, isbn, removed);
    return removed;
}

void BookBST::rebuildFrom(const BookList& books) {
    clear();
    for (BookNode* cur = books.getHead(); cur != nullptr; cur = cur->next) {
        insert(cur);
    }
}

void BookBST::clear() {
    freeNodes(root);
    root = nullptr;
}
