#include <iostream>
#include <chrono>
#include <string>
#include "loader.h"
#include "linked_list.h"
#include "hash_table.h"
#include "avl_tree.h"
using namespace std;
using namespace std::chrono;

static int failed = 0;
void check(const char* name, bool ok) {
    cout << (ok ? "[PASS] " : "[FAIL] ") << name << endl;
    if (!ok) failed++;
}

// Runs a piece of code and returns how long it took in milliseconds
template <typename F>
double timeMs(F f) {
    steady_clock::time_point start = steady_clock::now();
    f();
    steady_clock::time_point end = steady_clock::now();
    return duration<double, milli>(end - start).count();
}

int main(int argc, char* argv[]) {
    string path = (argc > 1) ? argv[1] : "data/sample.csv";

    vector<Record> data = loadRecords(path);
    cout << "Loaded " << data.size() << " records from " << path << endl;
    check("records were loaded", !data.empty());
    if (data.empty()) return 1;

    SinglyLinkedList list;
    HashTable table;
    AVLTree tree;

    double tList = timeMs([&]() { for (size_t i = 0; i < data.size(); i++) list.insertUnchecked(data[i]); });
    double tHash = timeMs([&]() { for (size_t i = 0; i < data.size(); i++) table.insert(data[i]); });
    double tAvl  = timeMs([&]() { for (size_t i = 0; i < data.size(); i++) tree.insert(data[i]); });
    cout << "Insert time (ms) - list: " << tList << ", hash: " << tHash << ", avl: " << tAvl << endl;

    check("linked list size matches", list.size() == data.size());
    check("hash table size matches", table.size() == data.size());
    check("avl tree size matches", tree.size() == data.size());

    // every structure must find a record taken from the middle of the file
    long long probe = data[data.size() / 2].phone;
    check("linked list finds probe record", list.search(probe) != nullptr);
    check("hash table finds probe record", table.search(probe) != nullptr);
    check("avl tree finds probe record", tree.search(probe) != nullptr);

    // all three structures must give the same answer for the same range query
    long long lo = 3100000000LL, hi = 3200000000LL;
    size_t a = list.rangeCount(lo, hi);
    size_t b = table.rangeCount(lo, hi);
    size_t c = tree.rangeCount(lo, hi);
    cout << "Range query count: " << a << endl;
    check("range query agrees across all three structures", a == b && b == c);

   cout << "AVL height: " << tree.height()
         << ", hash buckets: " << table.bucketCount()
         << ", longest chain: " << table.maxChain() << endl;
    return failed;
}