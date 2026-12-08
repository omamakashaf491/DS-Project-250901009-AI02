#include <iostream>
#include "hash_table.h"
using namespace std;

static int failed = 0;
void check(const char* name, bool ok) {
    cout << (ok ? "[PASS] " : "[FAIL] ") << name << endl;
    if (!ok) failed++;
}

int main() {
    HashTable table;
    table.insert({3001111111, "Ali",   "Lahore",    "Basic",   100.0});
    table.insert({3002222222, "Sara",  "Karachi",   "Premium", 250.5});
    table.insert({3003333333, "Bilal", "Islamabad", "Basic",   75.0});

    check("insert 3 records", table.size() == 3);
    check("duplicate phone rejected", !table.insert({3001111111, "Ali", "Lahore", "Basic", 100.0}));

    Record* r = table.search(3002222222);
    check("search finds existing record", r != nullptr && r->name == "Sara");

    check("update balance", table.updateBalance(3002222222, 999.0) && table.search(3002222222)->balance == 999.0);
    check("range query returns 2", table.rangeCount(3001111111, 3002222222) == 2);
    check("delete existing record", table.remove(3001111111) && table.size() == 2);

    for (int i = 0; i < 1000; i++)
        table.insert({4000000000LL + i, "User", "Lahore", "Basic", 0.0});
    check("size after 1000 more inserts", table.size() == 1002);
    check("search works after resize", table.search(4000000500LL) != nullptr);
    check("table resized", table.bucketCount() > 101);

    cout << "Buckets: " << table.bucketCount() << ", longest chain: " << table.maxChain() << endl;
    return failed;
}