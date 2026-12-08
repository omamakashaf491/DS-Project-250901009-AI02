#include <iostream>
#include "linked_list.h"
using namespace std;

int main() {
    SinglyLinkedList list;
    list.insert({3001111111, "Ali",   "Lahore",    "Basic",   100.0});
    list.insert({3002222222, "Sara",  "Karachi",   "Premium", 250.5});
    list.insert({3003333333, "Bilal", "Islamabad", "Basic",   75.0});

    cout << "Size (3 hona chahiye): " << list.size() << endl;
    cout << "Duplicate insert (0 hona chahiye): "
         << list.insert({3001111111, "Ali", "Lahore", "Basic", 100.0}) << endl;

    Record* r = list.search(3002222222);
    cout << "Search Sara: " << (r ? r->name : "not found") << endl;

    list.updateBalance(3002222222, 999.0);
    cout << "Sara new balance (999 hona chahiye): " << list.search(3002222222)->balance << endl;

    cout << "Range 3001111111 se 3002222222 (2 hona chahiye): "
         << list.rangeCount(3001111111, 3002222222) << endl;

    cout << "Delete Ali (1 hona chahiye): " << list.remove(3001111111) << endl;
    cout << "Size ab (2 hona chahiye): " << list.size() << endl;
    return 0;
}