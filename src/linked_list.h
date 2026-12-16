#pragma once
#include "record.h"
#include <cstddef>

class SinglyLinkedList {
private:
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r) : data(r), next(nullptr) {}
    };

    Node* head;
    size_t count;

public:
    SinglyLinkedList() : head(nullptr), count(0) {}

    // destructor: saari nodes delete karta hai (memory leak se bachne ke liye)
    ~SinglyLinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // copy band hai, warna do lists ek hi nodes ko delete kar dengi
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    // search: phone se record dhoondo, na mile to nullptr
    Record* search(long long phone) {
        Node* cur = head;
        while (cur != nullptr) {
            if (cur->data.phone == phone) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    // insert: duplicate phone ho to false, warna head par add karke true
    bool insert(const Record& r) {
        if (search(r.phone) != nullptr) return false;
        Node* n = new Node(r);
        n->next = head;
        head = n;
        count++;
        return true;
    }

    // update: balance badlo
    bool updateBalance(long long phone, double newBalance) {
        Record* r = search(phone);
        if (r == nullptr) return false;
        r->balance = newBalance;
        return true;
    }

    // delete: prev pointer se node ko list se nikalo
    bool remove(long long phone) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur != nullptr && cur->data.phone != phone) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) return false;          // mila nahi
        if (prev == nullptr) head = cur->next;     // pehla node tha
        else prev->next = cur->next;               // beech ya aakhir ka node
        delete cur;
        count--;
        return true;
    }

    // range query: lo se hi ke darmiyan kitne numbers hain
    size_t rangeCount(long long lo, long long hi) const {
        size_t c = 0;
        for (Node* cur = head; cur != nullptr; cur = cur->next)
            if (cur->data.phone >= lo && cur->data.phone <= hi) c++;
        return c;
    }
       // Fast insert at the head without the duplicate check.
    // Use only when the keys are already known to be unique (e.g. bulk loading).
    void insertUnchecked(const Record& r) {
        Node* n = new Node(r);
        n->next = head;
        head = n;
        count++;
    }
    size_t size() const { return count; }
};