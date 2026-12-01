#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "OneLinkedList.hpp"

using namespace std;

inline int hashValue(const string& s, int cap) {
    unsigned int h = 0;
    for (unsigned char c : s) {
        h = h * 31 + c;
    }
    return static_cast<int>(h % cap);
}

inline int hashValue(int x, int cap) {
    unsigned int u = static_cast<unsigned int>(x);
    return static_cast<int>(u % cap);
}

template <typename T>
struct HashSet {
    OneLinkedList<T>* buckets;
    int bucketCount;
    int count;
};

template <typename T>
void initSet(HashSet<T>* set, int initialBuckets = 16) {
    if (!set) return;
    set->bucketCount = initialBuckets > 0 ? initialBuckets : 16;
    set->count = 0;
    set->buckets = new OneLinkedList<T>[set->bucketCount];
    for (int i = 0; i < set->bucketCount; ++i) {
        createList(&set->buckets[i]);
    }
}

template <typename T>
void destroySet(HashSet<T>* set) {
    if (!set || !set->buckets) return;
    for (int i = 0; i < set->bucketCount; ++i) {
        destroyList(&set->buckets[i]);
    }
    delete[] set->buckets;
    set->buckets = nullptr;
    set->bucketCount = 0;
    set->count = 0;
}

template <typename T>
bool setAt(const HashSet<T>* set, const T& value) {
    if (!set || set->count == 0) return false;
    int idx = hashValue(value, set->bucketCount);
    SNode<T>* curr = set->buckets[idx].head;
    while (curr != nullptr) {
        if (curr->data == value) return true;
        curr = curr->next;
    }
    return false;
}

template <typename T>
void rehashSet(HashSet<T>* set, int newCap) {
    if (!set) return;
    if (newCap < 8) newCap = 8;
    OneLinkedList<T>* newBuckets = new OneLinkedList<T>[newCap];
    for (int i = 0; i < newCap; ++i) {
        createList(&newBuckets[i]);
    }

    for (int i = 0; i < set->bucketCount; ++i) {
        SNode<T>* curr = set->buckets[i].head;
        while (curr != nullptr) {
            int newIdx = hashValue(curr->data, newCap);
            push_back(&newBuckets[newIdx], curr->data);
            curr = curr->next;
        }
        destroyList(&set->buckets[i]);
    }
    delete[] set->buckets;

    set->buckets = newBuckets;
    set->bucketCount = newCap;
}

template <typename T>
bool setAdd(HashSet<T>* set, const T& value) {
    if (!set || setAt(set, value)) return false;

    if (set->count + 1 > set->bucketCount * 0.75) {
        rehashSet(set, set->bucketCount * 2);
    }

    int idx = hashValue(value, set->bucketCount);
    push_back(&set->buckets[idx], value);
    set->count++;
    return true;
}

template <typename T>
bool setDel(HashSet<T>* set, const T& value) {
    if (!set || !setAt(set, value)) return false;
    int idx = hashValue(value, set->bucketCount);
    deletingByValue(&set->buckets[idx], value);
    set->count--;
    return true;
}

template <typename T>
vector<T> setElements(const HashSet<T>* set) {
    vector<T> res;
    if (!set) return res;
    res.reserve(set->count);
    for (int i = 0; i < set->bucketCount; ++i) {
        SNode<T>* curr = set->buckets[i].head;
        while (curr != nullptr) {
            res.push_back(curr->data);
            curr = curr->next;
        }
    }
    return res;
}

template <typename T>
void setPrint(const HashSet<T>* set) {
    vector<T> elems = setElements(set);
    cout << "{ ";
    for (size_t i = 0; i < elems.size(); ++i) {
        cout << elems[i] << (i + 1 < elems.size() ? ", " : "");
    }
    cout << " }" << endl;
}
