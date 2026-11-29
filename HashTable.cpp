#include "HashTable.h"

HashTable::HashTable(int initialBuckets) {
    bucketCount = initialBuckets;
    if (bucketCount < 8) {
        bucketCount = 8;
    }
    distinctKeys = 0;

    buckets = new Node*[bucketCount];
    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = nullptr;
    }
}

HashTable::~HashTable() {
    clear();
    delete[] buckets;
    buckets = nullptr;
}

unsigned int HashTable::hashKey(string key) {
    // Simple polynomial hash. Unsigned overflow is allowed and wraps around.
    unsigned int hash = 0;
    for (int i = 0; i < (int)key.length(); i++) {
        hash = hash * 31 + (unsigned int)key[i];
    }
    return hash;
}

HashTable::Node* HashTable::findNode(string key, unsigned int hash) const {
    int index = (int)(hash % (unsigned int)bucketCount);
    Node* current = buckets[index];
    while (current != nullptr) {
        if (current->hash == hash && current->key == key) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void HashTable::rehash() {
    int newCount = bucketCount * 2;
    Node** newBuckets = new Node*[newCount];
    for (int i = 0; i < newCount; i++) {
        newBuckets[i] = nullptr;
    }

    for (int i = 0; i < bucketCount; i++) {
        Node* current = buckets[i];
        while (current != nullptr) {
            Node* next = current->next;
            int index = (int)(current->hash % (unsigned int)newCount);
            current->next = newBuckets[index];
            newBuckets[index] = current;
            current = next;
        }
    }

    delete[] buckets;
    buckets = newBuckets;
    bucketCount = newCount;
}

void HashTable::add(string key) {
    unsigned int hash = hashKey(key);
    Node* existing = findNode(key, hash);
    if (existing != nullptr) {
        existing->count++;
        return;
    }

    if ((double)(distinctKeys + 1) / bucketCount > 0.75) {
        rehash();
    }

    int index = (int)(hash % (unsigned int)bucketCount);
    Node* node = new Node;
    node->key = key;
    node->hash = hash;
    node->count = 1;
    node->next = buckets[index];
    buckets[index] = node;
    distinctKeys++;
}

bool HashTable::remove(string key) {
    unsigned int hash = hashKey(key);
    int index = (int)(hash % (unsigned int)bucketCount);

    Node* previous = nullptr;
    Node* current = buckets[index];
    while (current != nullptr) {
        if (current->hash == hash && current->key == key) {
            if (current->count > 1) {
                current->count--;
            } else {
                if (previous == nullptr) {
                    buckets[index] = current->next;
                } else {
                    previous->next = current->next;
                }
                delete current;
                distinctKeys--;
            }
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

int HashTable::getCount(string key) const {
    Node* node = findNode(key, hashKey(key));
    if (node == nullptr) {
        return 0;
    }
    return node->count;
}

bool HashTable::contains(string key) const {
    return getCount(key) > 0;
}

int HashTable::size() const {
    return distinctKeys;
}

int HashTable::getBucketCount() const {
    return bucketCount;
}

double HashTable::loadFactor() const {
    if (bucketCount == 0) {
        return 0.0;
    }
    return (double)distinctKeys / bucketCount;
}

void HashTable::clear() {
    for (int i = 0; i < bucketCount; i++) {
        Node* current = buckets[i];
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        buckets[i] = nullptr;
    }
    distinctKeys = 0;
}
