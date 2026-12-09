#pragma once
#include "record.h"
#include <cstddef>

class AVLTree {
private:
    struct Node {
        Record data;
        Node* left;
        Node* right;
        int height;   // leaf ki height 1
        Node(const Record& r) : data(r), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root;
    size_t count;

    static int h(Node* n) { return n ? n->height : 0; }
    static int maxOf(int a, int b) { return a > b ? a : b; }
    static void updateHeight(Node* n) { n->height = 1 + maxOf(h(n->left), h(n->right)); }
    // balance factor = height(left) - height(right)
    static int balanceOf(Node* n) { return n ? h(n->left) - h(n->right) : 0; }

    // right rotation: y ka left bachcha x upar aata hai
    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* t2 = x->right;
        x->right = y;
        y->left = t2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    // left rotation: x ka right bachcha y upar aata hai
    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* t2 = y->left;
        y->left = x;
        x->right = t2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // height theek karo, balance dekho, zarurat ho to sahi rotation lagao
    static Node* rebalance(Node* n) {
        updateHeight(n);
        int b = balanceOf(n);
        if (b > 1) {                           // left heavy
            if (balanceOf(n->left) < 0)        // LR case
                n->left = rotateLeft(n->left);
            return rotateRight(n);             // LL case (ya LR ka doosra step)
        }
        if (b < -1) {                          // right heavy
            if (balanceOf(n->right) > 0)       // RL case
                n->right = rotateRight(n->right);
            return rotateLeft(n);              // RR case (ya RL ka doosra step)
        }
        return n;
    }

    Node* insertNode(Node* n, const Record& r, bool& inserted) {
        if (n == nullptr) { inserted = true; return new Node(r); }
        if (r.phone < n->data.phone)      n->left  = insertNode(n->left, r, inserted);
        else if (r.phone > n->data.phone) n->right = insertNode(n->right, r, inserted);
        else return n;                     // duplicate phone
        return rebalance(n);
    }

    Node* removeNode(Node* n, long long phone, bool& removed) {
        if (n == nullptr) return nullptr;
        if (phone < n->data.phone)      n->left  = removeNode(n->left, phone, removed);
        else if (phone > n->data.phone) n->right = removeNode(n->right, phone, removed);
        else {
            removed = true;
            if (n->left == nullptr || n->right == nullptr) {
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            // do bachche: right subtree ka sab se chhota node (successor)
            Node* s = n->right;
            while (s->left != nullptr) s = s->left;
            long long succKey = s->data.phone;
            n->data = s->data;
            bool dummy = false;
            n->right = removeNode(n->right, succKey, dummy);
        }
        return rebalance(n);
    }

    size_t rangeOf(Node* n, long long lo, long long hi) const {
        if (n == nullptr) return 0;
        if (n->data.phone < lo) return rangeOf(n->right, lo, hi);
        if (n->data.phone > hi) return rangeOf(n->left, lo, hi);
        return 1 + rangeOf(n->left, lo, hi) + rangeOf(n->right, lo, hi);
    }

    void destroy(Node* n) {
        if (n == nullptr) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    AVLTree() : root(nullptr), count(0) {}
    ~AVLTree() { destroy(root); }

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    Record* search(long long phone) {
        Node* cur = root;
        while (cur != nullptr) {
            if (phone == cur->data.phone) return &cur->data;
            cur = (phone < cur->data.phone) ? cur->left : cur->right;
        }
        return nullptr;
    }

    bool insert(const Record& r) {
        bool inserted = false;
        root = insertNode(root, r, inserted);
        if (inserted) count++;
        return inserted;
    }

    bool updateBalance(long long phone, double newBalance) {
        Record* r = search(phone);
        if (r == nullptr) return false;
        r->balance = newBalance;
        return true;
    }

    bool remove(long long phone) {
        bool removed = false;
        root = removeNode(root, phone, removed);
        if (removed) count--;
        return removed;
    }

    size_t rangeCount(long long lo, long long hi) const { return rangeOf(root, lo, hi); }
    int height() const { return h(root); }
    size_t size() const { return count; }
    long long rootKey() const { return root ? root->data.phone : -1; }   // sirf testing ke liye
};