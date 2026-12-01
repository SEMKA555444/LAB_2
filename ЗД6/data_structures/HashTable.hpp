#pragma once

#include <string>
#include "Array.hpp"

using namespace std;

enum SlotState { EMPTY, OCCUPIED, DELETED };

template <typename K, typename V>
struct HashEntry {
    K key;
    V value;
    SlotState state = EMPTY;
};

inline unsigned int computeRawHash(int key) {
    unsigned int u = static_cast<unsigned int>(key);
    u = ((u >> 16) ^ u) * 0x45d9f3bu;
    u = ((u >> 16) ^ u) * 0x45d9f3bu;
    u = (u >> 16) ^ u;
    return u;
}

inline unsigned int computeRawHash(char key) {
    return computeRawHash(static_cast<int>(static_cast<unsigned char>(key)));
}

inline unsigned int computeRawHash(const string& key) {
    unsigned int h = 2166136261u;
    for (unsigned char c : key) {
        h ^= c;
        h *= 16777619u;
    }
    return h;
}

template <typename K, typename V>
struct HashTable {
    Array<HashEntry<K, V>> slots;
    int capacity;
    int count;
    bool useDoubleHashing;
    int totalInsertProbes;
    int totalFindProbes;
};

template <typename K, typename V>
void initTable(HashTable<K, V>* ht, int cap = 101, bool useDoubleHash = false) {
    if (!ht) return;
    ht->capacity = cap > 2 ? cap : 101;
    ht->count = 0;
    ht->useDoubleHashing = useDoubleHash;
    ht->totalInsertProbes = 0;
    ht->totalFindProbes = 0;
    create(&ht->slots, ht->capacity);
    for (int i = 0; i < ht->capacity; ++i) {
        push_back(&ht->slots, HashEntry<K, V>{});
    }
}

template <typename K, typename V>
void destroyTable(HashTable<K, V>* ht) {
    if (!ht) return;
    destroy(&ht->slots);
    ht->capacity = 0;
    ht->count = 0;
}

template <typename K, typename V>
int getStep(const HashTable<K, V>* ht, const K& key) {
    if (!ht->useDoubleHashing) return 1;
    unsigned int h = computeRawHash(key);
    return static_cast<int>((h % (ht->capacity - 1)) + 1);
}

template <typename K, typename V>
int getHash1(const HashTable<K, V>* ht, const K& key) {
    return static_cast<int>(computeRawHash(key) % ht->capacity);
}

template <typename K, typename V>
bool insertTable(HashTable<K, V>* ht, const K& key, const V& value) {
    if (!ht || ht->count >= ht->capacity) return false;

    int h1 = getHash1(ht, key);
    int step = getStep(ht, key);
    int firstDeleted = -1;
    int probes = 0;

    for (int i = 0; i < ht->capacity; ++i) {
        probes++;
        int idx = (h1 + i * step) % ht->capacity;
        HashEntry<K, V>& entry = ht->slots.data[idx];

        if (entry.state == OCCUPIED) {
            if (entry.key == key) {
                entry.value = value;
                ht->totalInsertProbes += probes;
                return true;
            }
        } else if (entry.state == DELETED) {
            if (firstDeleted == -1) firstDeleted = idx;
        } else {
            int target = (firstDeleted != -1) ? firstDeleted : idx;
            ht->slots.data[target].key = key;
            ht->slots.data[target].value = value;
            ht->slots.data[target].state = OCCUPIED;
            ht->count++;
            ht->totalInsertProbes += probes;
            return true;
        }
    }

    if (firstDeleted != -1) {
        ht->slots.data[firstDeleted].key = key;
        ht->slots.data[firstDeleted].value = value;
        ht->slots.data[firstDeleted].state = OCCUPIED;
        ht->count++;
        ht->totalInsertProbes += probes;
        return true;
    }

    return false;
}

template <typename K, typename V>
bool findTable(HashTable<K, V>* ht, const K& key, V& outValue) {
    if (!ht) return false;
    int h1 = getHash1(ht, key);
    int step = getStep(ht, key);
    int probes = 0;

    for (int i = 0; i < ht->capacity; ++i) {
        probes++;
        int idx = (h1 + i * step) % ht->capacity;
        const HashEntry<K, V>& entry = ht->slots.data[idx];

        if (entry.state == EMPTY) {
            ht->totalFindProbes += probes;
            return false;
        }
        if (entry.state == OCCUPIED && entry.key == key) {
            outValue = entry.value;
            ht->totalFindProbes += probes;
            return true;
        }
    }

    ht->totalFindProbes += probes;
    return false;
}

template <typename K, typename V>
bool containsTable(HashTable<K, V>* ht, const K& key) {
    V dummy;
    return findTable(ht, key, dummy);
}

template <typename K, typename V>
bool removeTable(HashTable<K, V>* ht, const K& key) {
    if (!ht) return false;
    int h1 = getHash1(ht, key);
    int step = getStep(ht, key);

    for (int i = 0; i < ht->capacity; ++i) {
        int idx = (h1 + i * step) % ht->capacity;
        HashEntry<K, V>& entry = ht->slots.data[idx];
        if (entry.state == EMPTY) return false;
        if (entry.state == OCCUPIED && entry.key == key) {
            entry.state = DELETED;
            ht->count--;
            return true;
        }
    }
    return false;
}
