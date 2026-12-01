#pragma once

#include <iostream>
#include "DoublyLinkedList.hpp"

using namespace std;

struct CacheItem {
    int key;
    int value;
};

struct LRUHashNode {
    int key;
    DNode<CacheItem>* listNode;
    LRUHashNode* next;
};

struct LRUCache {
    DoublyLinkedList<CacheItem> list;
    LRUHashNode** buckets;
    int bucketCount;
    int capacity;
    int currentSize;
};

inline int lruHash(int key, int bucketCount) {
    unsigned int u = static_cast<unsigned int>(key);
    return static_cast<int>((u * 2654435761u) % bucketCount);
}

inline LRUHashNode* findHashNode(const LRUCache* cache, int key) {
    int idx = lruHash(key, cache->bucketCount);
    LRUHashNode* curr = cache->buckets[idx];
    while (curr) {
        if (curr->key == key) return curr;
        curr = curr->next;
    }
    return nullptr;
}

inline void insertHashNode(LRUCache* cache, int key, DNode<CacheItem>* listNode) {
    int idx = lruHash(key, cache->bucketCount);
    LRUHashNode* newNode = new LRUHashNode{key, listNode, cache->buckets[idx]};
    cache->buckets[idx] = newNode;
}

inline void removeHashNode(LRUCache* cache, int key) {
    int idx = lruHash(key, cache->bucketCount);
    LRUHashNode* curr = cache->buckets[idx];
    LRUHashNode* prev = nullptr;
    while (curr) {
        if (curr->key == key) {
            if (prev) prev->next = curr->next;
            else cache->buckets[idx] = curr->next;
            delete curr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

inline void moveToHead(LRUCache* cache, DNode<CacheItem>* node) {
    if (!node || node == cache->list.head) return;

    if (node->prev) node->prev->next = node->next;
    if (node->next) node->next->prev = node->prev;
    else cache->list.tail = node->prev;

    node->prev = nullptr;
    node->next = cache->list.head;
    if (cache->list.head) cache->list.head->prev = node;
    cache->list.head = node;
    if (!cache->list.tail) cache->list.tail = node;
}

inline void initLRU(LRUCache* cache, int cap) {
    if (!cache) return;
    cache->capacity = cap > 0 ? cap : 1;
    cache->currentSize = 0;
    createList(&cache->list);
    cache->bucketCount = cache->capacity * 2 + 7;
    cache->buckets = new LRUHashNode*[cache->bucketCount];
    for (int i = 0; i < cache->bucketCount; ++i) {
        cache->buckets[i] = nullptr;
    }
}

inline void destroyLRU(LRUCache* cache) {
    if (!cache) return;
    deleteList(&cache->list);
    if (cache->buckets) {
        for (int i = 0; i < cache->bucketCount; ++i) {
            LRUHashNode* curr = cache->buckets[i];
            while (curr) {
                LRUHashNode* next = curr->next;
                delete curr;
                curr = next;
            }
        }
        delete[] cache->buckets;
        cache->buckets = nullptr;
    }
    cache->currentSize = 0;
}

inline int lruGet(LRUCache* cache, int key) {
    if (!cache) return -1;
    LRUHashNode* hNode = findHashNode(cache, key);
    if (!hNode) return -1;
    moveToHead(cache, hNode->listNode);
    return hNode->listNode->data.value;
}

inline void lruSet(LRUCache* cache, int key, int value) {
    if (!cache) return;
    LRUHashNode* hNode = findHashNode(cache, key);
    if (hNode) {
        hNode->listNode->data.value = value;
        moveToHead(cache, hNode->listNode);
        return;
    }

    if (cache->currentSize >= cache->capacity && cache->list.tail != nullptr) {
        int evictedKey = cache->list.tail->data.key;
        pop_back(&cache->list);
        removeHashNode(cache, evictedKey);
        cache->currentSize--;
    }

    push_front(&cache->list, CacheItem{key, value});
    insertHashNode(cache, key, cache->list.head);
    cache->currentSize++;
}

inline void printLRUState(const LRUCache* cache) {
    cout << "Состояние кэша (от свежих к старым): [ ";
    DNode<CacheItem>* curr = cache->list.head;
    while (curr) {
        cout << "(" << curr->data.key << " -> " << curr->data.value << ") ";
        curr = curr->next;
    }
    cout << "]" << endl;
}
