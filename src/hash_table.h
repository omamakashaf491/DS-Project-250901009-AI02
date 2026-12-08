#pragma once
#include "record.h"
#include <cstddef>

class HashTable {
private:
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r) : data(r), next(nullptr) {}
    };

    Node** buckets;        // array of chain heads
    size_t capacity;       // kitne buckets hain
    size_t count;          // kitne records hain

    size_t hashFn(long long phone) const {
        return (size_t)(phone % (long long)capacity);
    }

    // load factor 0.75 se zyada ho to array double karo aur nodes dobara baanto
    void resize() {
        size_t newCap = capacity * 2 + 1;
        Node** newBuckets = new Node*[newCap];
        for (size_t i = 0; i < newCap; i++) newBuckets[i] = nullptr;

        size_t oldCap = capacity;
        capacity = newCap;     // hashFn ab naya capacity use karega

        for (size_t i = 0; i < oldCap; i++) {
            Node* cur = buckets[i];
            while (cur != nullptr) {
                Node* nextNode = cur->next;        // pehle next yaad rakho
                size_t idx = hashFn(cur->data.phone);
                cur->next = newBuckets[idx];       // naye bucket ke head par lagao
                newBuckets[idx] = cur;
                cur = nextNode;
            }
        }
        delete[] buckets;
        buckets = newBuckets;
    }

public:
    HashTable(size_t initialCapacity = 101) : capacity(initialCapacity), count(0) {
        buckets = new Node*[capacity];
        for (size_t i = 0; i < capacity; i++) buckets[i] = nullptr;
    }

    ~HashTable() {
        for (size_t i = 0; i < capacity; i++) {
            Node* cur = buckets[i];
            while (cur != nullptr) {
                Node* temp = cur;
                cur = cur->next;
                delete temp;
            }
        }
        delete[] buckets;
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    Record* search(long long phone) {
        Node* cur = buckets[hashFn(phone)];
        while (cur != nullptr) {
            if (cur->data.phone == phone) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    // duplicate ho to false, warna add karke true
    bool insert(const Record& r) {
        if (search(r.phone) != nullptr) return false;
        size_t idx = hashFn(r.phone);
        Node* n = new Node(r);
        n->next = buckets[idx];
        buckets[idx] = n;
        count++;
        if ((double)count / capacity > 0.75) resize();
        return true;
    }

    bool updateBalance(long long phone, double newBalance) {
        Record* r = search(phone);
        if (r == nullptr) return false;
        r->balance = newBalance;
        return true;
    }

    bool remove(long long phone) {
        size_t idx = hashFn(phone);
        Node* cur = buckets[idx];
        Node* prev = nullptr;
        while (cur != nullptr && cur->data.phone != phone) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) return false;
        if (prev == nullptr) buckets[idx] = cur->next;
        else prev->next = cur->next;
        delete cur;
        count--;
        return true;
    }

    // hash table sorted nahi hota, isliye poora table scan karna parta hai
    size_t rangeCount(long long lo, long long hi) const {
        size_t c = 0;
        for (size_t i = 0; i < capacity; i++)
            for (Node* cur = buckets[i]; cur != nullptr; cur = cur->next)
                if (cur->data.phone >= lo && cur->data.phone <= hi) c++;
        return c;
    }

    size_t size() const { return count; }
    size_t bucketCount() const { return capacity; }

    // sab se lambi chain (collision analysis ke liye report mein kaam aayega)
    size_t maxChain() const {
        size_t best = 0;
        for (size_t i = 0; i < capacity; i++) {
            size_t len = 0;
            for (Node* cur = buckets[i]; cur != nullptr; cur = cur->next) len++;
            if (len > best) best = len;
        }
        return best;
    }
};