#include <iostream>
#include "avl_tree.h"
using namespace std;

static int failed = 0;
void check(const char* name, bool ok) {
    cout << (ok ? "[PASS] " : "[FAIL] ") << name << endl;
    if (!ok) failed++;
}

static Record rec(long long phone) { return {phone, "User", "Lahore", "Basic", 100.0}; }

int main() {
    const long long B = 3000000000LL;

    // lecture wala example: 10, 20, 30, 40, 50, 25
    AVLTree t;
    long long keys[] = {10, 20, 30, 40, 50, 25};
    for (long long k : keys) t.insert(rec(B + k));
    check("insert 6 keys", t.size() == 6);
    check("root is 30 after rotations", t.rootKey() == B + 30);
    check("height is 3", t.height() == 3);
    check("duplicate phone rejected", !t.insert(rec(B + 30)));
    check("search existing", t.search(B + 25) != nullptr);
    check("search missing", t.search(B + 99) == nullptr);
    check("update balance", t.updateBalance(B + 25, 999.0) && t.search(B + 25)->balance == 999.0);
    check("range query 20..40 returns 4", t.rangeCount(B + 20, B + 40) == 4);
    check("delete leaf", t.remove(B + 10) && t.search(B + 10) == nullptr);
    check("delete root with two children", t.remove(B + 30) && t.search(B + 30) == nullptr);
    check("other keys survive delete", t.search(B + 40) != nullptr && t.search(B + 25) != nullptr);
    check("size after deletes", t.size() == 4);

    // sorted order: BST yahan linked list ban jata, AVL balanced rehta hai
    AVLTree sorted;
    for (int i = 0; i < 10000; i++) sorted.insert(rec(B + i));
    check("sorted insert 10000 keys", sorted.size() == 10000);
    check("height stays small (<= 20)", sorted.height() <= 20);
    cout << "Height after 10000 sorted inserts: " << sorted.height() << endl;

    for (int i = 1; i < 10000; i += 2) sorted.remove(B + i);   // sirf taaq (odd) numbers hatao
    bool allOk = true;
    for (int i = 0; i < 10000; i++) {
        bool found = sorted.search(B + i) != nullptr;
        if (found != (i % 2 == 0)) { allOk = false; break; }
    }
    check("only even keys remain after deleting odd keys", allOk && sorted.size() == 5000);
    check("height still small after deletes", sorted.height() <= 20);
    return failed;
}