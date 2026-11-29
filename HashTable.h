#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>

using namespace std;

// Manual hash table with separate chaining. It stores board-position keys
// and their repetition counts. Full keys are compared, so a hash collision
// cannot produce a false repetition result.
class HashTable {
private:
    struct Node {
        string key;
        unsigned int hash;
        int count;
        Node* next;
    };

    Node** buckets;
    int bucketCount;
    int distinctKeys;

    void rehash();
    Node* findNode(string key, unsigned int hash) const;

public:
    HashTable(int initialBuckets = 1024);
    ~HashTable();

    static unsigned int hashKey(string key);

    void add(string key);
    bool remove(string key);
    int getCount(string key) const;
    bool contains(string key) const;

    int size() const;           // number of distinct keys
    int getBucketCount() const;
    double loadFactor() const;
    void clear();
};

#endif
