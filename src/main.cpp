#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdlib>
#include "timer.h"
#include "loader.h"
#include "linked_list.h"
#include "hash_table.h"
#include "avl_tree.h"
using namespace std;

const char* DATA_PATH = "data/subscribers_100k.csv";

// All three structures are kept in sync, so every operation can be run on each of them
// and timed side by side.
struct Store {
    SinglyLinkedList list;
    HashTable table;
    AVLTree tree;
    vector<Record> data;     // loaded records, kept only to show sample phone numbers
};

// ---------- input helpers ----------
static long long askNumber(const char* prompt) {
    cout << prompt;
    long long v;
    while (!(cin >> v)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Please enter a number: ";
    }
    return v;
}

static double askDouble(const char* prompt) {
    cout << prompt;
    double v;
    while (!(cin >> v)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Please enter a number: ";
    }
    return v;
}

static string askWord(const char* prompt) {
    cout << prompt;
    string s;
    if (!(cin >> s)) exit(0);
    return s;
}

// ---------- one operation on one structure, with timing in microseconds ----------
template <typename S>
void searchOn(const char* name, S& s, long long phone) {
    double t0 = nowMs();
    Record* r = s.search(phone);
    double us = (nowMs() - t0) * 1000.0;
    cout << "  " << left << setw(13) << name;
    if (r != nullptr)
        cout << "found: " << r->name << ", " << r->city << ", " << r->package
             << ", balance " << r->balance;
    else
        cout << "not found";
    cout << "   (" << us << " us)" << endl;
}

template <typename S>
void insertOn(const char* name, S& s, const Record& rec) {
    double t0 = nowMs();
    bool ok = s.insert(rec);
    double us = (nowMs() - t0) * 1000.0;
    cout << "  " << left << setw(13) << name
         << (ok ? "inserted" : "rejected (phone already exists)")
         << "   (" << us << " us)" << endl;
}

template <typename S>
void updateOn(const char* name, S& s, long long phone, double balance) {
    double t0 = nowMs();
    bool ok = s.updateBalance(phone, balance);
    double us = (nowMs() - t0) * 1000.0;
    cout << "  " << left << setw(13) << name
         << (ok ? "balance updated" : "not found")
         << "   (" << us << " us)" << endl;
}

template <typename S>
void deleteOn(const char* name, S& s, long long phone) {
    double t0 = nowMs();
    bool ok = s.remove(phone);
    double us = (nowMs() - t0) * 1000.0;
    cout << "  " << left << setw(13) << name
         << (ok ? "deleted" : "not found")
         << "   (" << us << " us)" << endl;
}

template <typename S>
void rangeOn(const char* name, S& s, long long lo, long long hi) {
    double t0 = nowMs();
    size_t c = s.rangeCount(lo, hi);
    double us = (nowMs() - t0) * 1000.0;
    cout << "  " << left << setw(13) << name << c << " records"
         << "   (" << us << " us)" << endl;
}

// ---------- menu actions ----------
void loadDataset(Store*& store) {
    cout << "How many records?\n"
         << "  1) 10,000   2) 25,000   3) 50,000   4) 100,000\n";
    long long choice = askNumber("Choice: ");
    size_t sizes[] = {10000, 25000, 50000, 100000};
    if (choice < 1 || choice > 4) { cout << "Invalid choice." << endl; return; }
    size_t n = sizes[choice - 1];

    vector<Record> data = loadRecords(DATA_PATH, n);
    if (data.size() != n) {
        cout << "Could not read " << n << " records from " << DATA_PATH << endl;
        return;
    }

    delete store;                 // free the previous dataset (destructors free every node)
    store = new Store();

    double t0 = nowMs();
    for (size_t i = 0; i < data.size(); i++) store->list.insertUnchecked(data[i]);
    double tList = nowMs() - t0;

    t0 = nowMs();
    for (size_t i = 0; i < data.size(); i++) store->table.insert(data[i]);
    double tHash = nowMs() - t0;

    t0 = nowMs();
    for (size_t i = 0; i < data.size(); i++) store->tree.insert(data[i]);
    double tAvl = nowMs() - t0;

    store->data = data;
    cout << "Loaded " << n << " records into all three structures." << endl;
    cout << "  load time (ms): linked list " << tList << ", hash table " << tHash
         << ", AVL tree " << tAvl << endl;
    cout << "  (the linked list load skips the duplicate check; see report)" << endl;
}

void showSamples(Store* store) {
    cout << "Sample records (use these phone numbers to try the queries):" << endl;
    for (size_t i = 0; i < 5 && i < store->data.size(); i++) {
        const Record& r = store->data[i];
        cout << "  " << r.phone << "  " << r.name << ", " << r.city << ", "
             << r.package << ", balance " << r.balance << endl;
    }
}

void showStats(Store* store) {
    cout << "Linked list : " << store->list.size() << " records" << endl;
    cout << "Hash table  : " << store->table.size() << " records, "
         << store->table.bucketCount() << " buckets, longest chain "
         << store->table.maxChain() << endl;
    cout << "AVL tree    : " << store->tree.size() << " records, height "
         << store->tree.height() << endl;
}

void runExternal(const char* command) {
    cout << "Running: " << command << endl;
    int code = system(command);
    if (code != 0) cout << "Command failed. Compile it first (see README)." << endl;
}

int main() {
    Store* store = nullptr;
    cout << fixed << setprecision(2);
    cout << "=== Telecom Subscriber Lookup: Linked List vs AVL Tree vs Hash Table ===" << endl;

    while (true) {
        cout << "\n 1. Load dataset\n"
             << " 2. Show sample records\n"
             << " 3. Search by phone number\n"
             << " 4. Insert a new record\n"
             << " 5. Update balance\n"
             << " 6. Delete a record\n"
             << " 7. Range query (count)\n"
             << " 8. Structure statistics\n"
             << " 9. Run full timing benchmark (writes benchmarks/results.csv)\n"
             << "10. Run RAM benchmark (writes benchmarks/memory.csv)\n"
             << " 0. Exit\n";
        long long choice = askNumber("Choice: ");

        if (choice == 0) break;

        if (choice == 9) {
#ifdef _WIN32
            runExternal("benchmark.exe data/subscribers_100k.csv benchmarks/results.csv");
#else
            runExternal("./benchmark data/subscribers_100k.csv benchmarks/results.csv");
#endif
            continue;
        }
        if (choice == 10) {
#ifdef _WIN32
            runExternal("python benchmarks/run_memory.py .\\memory_bench.exe");
#else
            runExternal("python3 benchmarks/run_memory.py ./memory_bench");
#endif
            continue;
        }

        if (choice == 1) { loadDataset(store); continue; }

        if (choice < 1 || choice > 8) { cout << "Invalid choice." << endl; continue; }
        if (store == nullptr) { cout << "Load a dataset first (option 1)." << endl; continue; }

        if (choice == 2) {
            showSamples(store);
        } else if (choice == 3) {
            long long phone = askNumber("Phone number: ");
            searchOn("linked list", store->list, phone);
            searchOn("hash table", store->table, phone);
            searchOn("AVL tree", store->tree, phone);
        } else if (choice == 4) {
            Record rec;
            rec.phone   = askNumber("Phone number: ");
            rec.name    = askWord("Name (one word): ");
            rec.city    = askWord("City (one word): ");
            rec.package = askWord("Package (one word): ");
            rec.balance = askDouble("Balance: ");
            insertOn("linked list", store->list, rec);
            insertOn("hash table", store->table, rec);
            insertOn("AVL tree", store->tree, rec);
        } else if (choice == 5) {
            long long phone = askNumber("Phone number: ");
            double balance = askDouble("New balance: ");
            updateOn("linked list", store->list, phone, balance);
            updateOn("hash table", store->table, phone, balance);
            updateOn("AVL tree", store->tree, phone, balance);
        } else if (choice == 6) {
            long long phone = askNumber("Phone number: ");
            deleteOn("linked list", store->list, phone);
            deleteOn("hash table", store->table, phone);
            deleteOn("AVL tree", store->tree, phone);
        } else if (choice == 7) {
            long long lo = askNumber("From phone number: ");
            long long hi = askNumber("To phone number: ");
            rangeOn("linked list", store->list, lo, hi);
            rangeOn("hash table", store->table, lo, hi);
            rangeOn("AVL tree", store->tree, lo, hi);
        } else if (choice == 8) {
            showStats(store);
        }
    }

    delete store;
    cout << "Goodbye." << endl;
    return 0;
}