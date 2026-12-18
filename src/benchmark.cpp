#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <random>
#include <string>
#include "timer.h"
#include "loader.h"
#include "linked_list.h"
#include "hash_table.h"
#include "avl_tree.h"
using namespace std;
using namespace std::chrono;

const size_t QUERY_COUNT     = 10000;       // searches, updates and mixed operations per run
const size_t DELETE_COUNT    = 5000;        // distinct records deleted per run
const size_t RANGE_QUERIES   = 100;         // range queries per run
const long long RANGE_WIDTH  = 5000000LL;   // about 1% of the phone number space
const long long NEW_KEY_BASE = 4000000000LL; // keys for new inserts in the mixed workload (not in the dataset)

// One operation of the mixed workload: 0 = search, 1 = insert, 2 = update, 3 = delete
struct Op { int type; long long key; };

// The same workload is replayed on every structure, so the comparison is fair
struct Workload {
    vector<long long> searchKeys;
    vector<long long> rangeStarts;
    vector<Op> mixed;
};

struct Result {
    double insertMs, searchMs, updateMs, rangeMs, deleteMs, mixedMs;
    size_t searchHits, rangeTotal, deleteOk, mixedChecksum;   // used to verify all structures agree
};

// Runs a piece of code and returns how long it took in milliseconds
// Runs a piece of code and returns how long it took in milliseconds
template <typename F>
double timeMs(F f) {
    double start = nowMs();
    f();
    return nowMs() - start;
}

Workload makeWorkload(const vector<Record>& data, size_t n) {
    Workload w;
    mt19937 rng(12345);                       // fixed seed: same workload every run
    for (size_t i = 0; i < QUERY_COUNT; i++)
        w.searchKeys.push_back(data[rng() % n].phone);
    for (size_t i = 0; i < RANGE_QUERIES; i++)
        w.rangeStarts.push_back(3000000000LL + (long long)(rng() % 494000000));

    long long nextNew = NEW_KEY_BASE;
    for (size_t i = 0; i < QUERY_COUNT; i++) {
        int pick = (int)(rng() % 10);
        Op op;
        if (pick < 5)      { op.type = 0; op.key = data[rng() % n].phone; }   // 50% search
        else if (pick < 7) { op.type = 1; op.key = nextNew++; }               // 20% insert
        else if (pick < 9) { op.type = 2; op.key = data[rng() % n].phone; }   // 20% update
        else               { op.type = 3; op.key = data[rng() % n].phone; }   // 10% delete
        w.mixed.push_back(op);
    }
    return w;
}

// Works for any structure that has insert, search, updateBalance, remove and rangeCount
template <typename S>
Result runOne(const vector<Record>& data, size_t n, const Workload& w) {
    S s;
    Result r = Result();

    r.insertMs = timeMs([&]() {
        for (size_t i = 0; i < n; i++) s.insert(data[i]);
    });

    r.searchMs = timeMs([&]() {
        for (size_t i = 0; i < w.searchKeys.size(); i++)
            if (s.search(w.searchKeys[i]) != nullptr) r.searchHits++;
    });

    r.updateMs = timeMs([&]() {
        for (size_t i = 0; i < w.searchKeys.size(); i++)
            s.updateBalance(w.searchKeys[i], 1.0);
    });

    r.rangeMs = timeMs([&]() {
        for (size_t i = 0; i < w.rangeStarts.size(); i++)
            r.rangeTotal += s.rangeCount(w.rangeStarts[i], w.rangeStarts[i] + RANGE_WIDTH);
    });

    r.deleteMs = timeMs([&]() {
        for (size_t i = 0; i < DELETE_COUNT; i++)
            if (s.remove(data[i].phone)) r.deleteOk++;
    });

    r.mixedMs = timeMs([&]() {
        for (size_t i = 0; i < w.mixed.size(); i++) {
            const Op& op = w.mixed[i];
            if (op.type == 0) {
                if (s.search(op.key) != nullptr) r.mixedChecksum++;
            } else if (op.type == 1) {
                Record rec = {op.key, "New", "Lahore", "Basic", 0.0};
                if (s.insert(rec)) r.mixedChecksum++;
            } else if (op.type == 2) {
                if (s.updateBalance(op.key, 2.0)) r.mixedChecksum++;
            } else {
                if (s.remove(op.key)) r.mixedChecksum++;
            }
        }
    });
    return r;
}

// Appends one CSV row per operation: structure,n,operation,ops,total_ms,avg_us_per_op
void writeRows(ofstream& csv, const string& name, size_t n, const Result& r) {
    struct Row { const char* op; double ms; size_t ops; };
    Row rows[] = {
        {"insert", r.insertMs, n},
        {"search", r.searchMs, QUERY_COUNT},
        {"update", r.updateMs, QUERY_COUNT},
        {"range",  r.rangeMs,  RANGE_QUERIES},
        {"delete", r.deleteMs, DELETE_COUNT},
        {"mixed",  r.mixedMs,  QUERY_COUNT}
    };
    for (int i = 0; i < 6; i++)
        csv << name << "," << n << "," << rows[i].op << "," << rows[i].ops << ","
            << rows[i].ms << "," << (rows[i].ms * 1000.0 / rows[i].ops) << "\n";
}

void printResult(const string& name, const Result& r) {
    cout << left << setw(13) << name << right
         << setw(11) << r.insertMs << setw(11) << r.searchMs << setw(11) << r.updateMs
         << setw(11) << r.rangeMs  << setw(11) << r.deleteMs << setw(11) << r.mixedMs << endl;
}

void check(const char* name, bool ok) {
    cout << (ok ? "[PASS] " : "[FAIL] ") << name << endl;
}

int main(int argc, char* argv[]) {
    string dataPath = (argc > 1) ? argv[1] : "data/subscribers_100k.csv";
    string outPath  = (argc > 2) ? argv[2] : "benchmarks/results.csv";

    vector<Record> data = loadRecords(dataPath);
    if (data.empty()) { cout << "Could not load " << dataPath << endl; return 1; }
    cout << "Loaded " << data.size() << " records from " << dataPath << endl;

    ofstream csv(outPath.c_str());
    if (!csv.is_open()) { cout << "Could not open " << outPath << " for writing" << endl; return 1; }
    csv << "structure,n,operation,ops,total_ms,avg_us_per_op\n";

    size_t sizes[] = {10000, 25000, 50000, 100000};
    int failures = 0;
    cout << fixed << setprecision(2);

    for (int k = 0; k < 4; k++) {
        size_t n = sizes[k];
        if (n > data.size()) continue;

        cout << "\n=== N = " << n << " (times in ms) ===" << endl;
        cout << left << setw(13) << "structure" << right
             << setw(11) << "insert" << setw(11) << "search" << setw(11) << "update"
             << setw(11) << "range" << setw(11) << "delete" << setw(11) << "mixed" << endl;

        Workload w = makeWorkload(data, n);

        cout << "running linked list..." << endl;
        Result rl = runOne<SinglyLinkedList>(data, n, w);
        printResult("linked list", rl);
        cout << "running hash table..." << endl;
        Result rh = runOne<HashTable>(data, n, w);
        printResult("hash table", rh);
        cout << "running AVL tree..." << endl;
        Result ra = runOne<AVLTree>(data, n, w);
        printResult("avl tree", ra);

        writeRows(csv, "linked_list", n, rl);
        writeRows(csv, "hash_table", n, rh);
        writeRows(csv, "avl_tree", n, ra);
        csv.flush();

        // all three structures must give identical answers for the same workload
        bool agree = rl.searchHits == rh.searchHits && rh.searchHits == ra.searchHits
                  && rl.rangeTotal == rh.rangeTotal && rh.rangeTotal == ra.rangeTotal
                  && rl.deleteOk == rh.deleteOk && rh.deleteOk == ra.deleteOk
                  && rl.mixedChecksum == rh.mixedChecksum && rh.mixedChecksum == ra.mixedChecksum;
        check("all structures returned identical results", agree);
        if (!agree) failures++;
    }

    cout << "\nResults saved to " << outPath << endl;
    return failures;
}