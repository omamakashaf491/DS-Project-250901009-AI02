#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <vector>
#include "memory.h"
#include "loader.h"
#include "linked_list.h"
#include "hash_table.h"
#include "avl_tree.h"
using namespace std;

// Bulk-fill helpers. The linked list uses the unchecked insert: it builds the same
// nodes (same memory) without the very slow O(n^2) duplicate check.
void fill(SinglyLinkedList& s, const vector<Record>& d) {
    for (size_t i = 0; i < d.size(); i++) s.insertUnchecked(d[i]);
}
void fill(HashTable& s, const vector<Record>& d) {
    for (size_t i = 0; i < d.size(); i++) s.insert(d[i]);
}
void fill(AVLTree& s, const vector<Record>& d) {
    for (size_t i = 0; i < d.size(); i++) s.insert(d[i]);
}

// Builds one structure and appends: structure,n,peak_process_mb,structure_mb
template <typename S>
void measure(const string& name, const vector<Record>& data, double before, const string& outPath) {
    S s;
    fill(s, data);
    double after = currentMemoryMB();
    double peak  = peakMemoryMB();

    ofstream csv(outPath.c_str(), ios::app);
    csv << name << "," << data.size() << "," << peak << "," << (after - before) << "\n";
    cout << name << " N=" << data.size() << "  peak RAM: " << peak
         << " MB  structure only: " << (after - before) << " MB" << endl;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "usage: memory_bench <linked_list|hash_table|avl_tree> <N> [data.csv] [out.csv]" << endl;
        return 1;
    }
    string which   = argv[1];
    size_t n       = (size_t)atoll(argv[2]);
    string dataPath = (argc > 3) ? argv[3] : "data/subscribers_100k.csv";
    string outPath  = (argc > 4) ? argv[4] : "benchmarks/memory.csv";

    vector<Record> data = loadRecords(dataPath, n);
    if (data.size() != n) { cout << "Could not load " << n << " records" << endl; return 1; }

    // memory used before the structure exists (program + the loaded records)
    double before = currentMemoryMB();

    if (which == "linked_list")      measure<SinglyLinkedList>(which, data, before, outPath);
    else if (which == "hash_table")  measure<HashTable>(which, data, before, outPath);
    else if (which == "avl_tree")    measure<AVLTree>(which, data, before, outPath);
    else { cout << "unknown structure: " << which << endl; return 1; }
    return 0;
}