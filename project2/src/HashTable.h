/*
 * File:    HashTable.h
 * Author:  Joshua Barajas
 * Purpose: hash table with chaining, int keys
 */

#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <list>
#include <vector>

template <typename V>
class HashTable {
private:
    struct Entry {
        int key;
        V value;
    };

    std::vector<std::list<Entry> > buckets;
    int nBuckets;
    int count;

    int hashIndex(int key) const;   // key to bucket number
public:
    HashTable(int n = 61);

    void insert(int key, const V &value);   // adds or updates
    bool find(int key, V &out) const;       // true if found

    int size() const { return count; }
    int bucketCount() const { return nBuckets; }
    double loadFactor() const;              // count / buckets
    int longestChain() const;               // biggest bucket
};

template <typename V>
HashTable<V>::HashTable(int n) : nBuckets(n), count(0) {
    // one empty list per bucket
    buckets.resize(nBuckets);
}

template <typename V>
int HashTable<V>::hashIndex(int key) const {
    return key % nBuckets;
}

template <typename V>
void HashTable<V>::insert(int key, const V &value) {
    std::list<Entry> &chain = buckets[hashIndex(key)];

    // key already here, so update it
    for (Entry &e : chain) {
        if (e.key == key) {
            e.value = value;
            return;
        }
    }

    // new key goes on the end of the chain
    Entry fresh;
    fresh.key = key;
    fresh.value = value;
    chain.push_back(fresh);
    count++;
}

template <typename V>
bool HashTable<V>::find(int key, V &out) const {
    const std::list<Entry> &chain = buckets[hashIndex(key)];

    for (const Entry &e : chain) {
        if (e.key == key) {
            out = e.value;
            return true;
        }
    }
    return false;   // checked the whole chain
}

template <typename V>
double HashTable<V>::loadFactor() const {
    // cast first so it is not integer division
    return static_cast<double>(count) / nBuckets;
}

template <typename V>
int HashTable<V>::longestChain() const {
    int longest = 0;
    for (const std::list<Entry> &chain : buckets) {
        int len = static_cast<int>(chain.size());
        if (len > longest) longest = len;
    }
    return longest;
}

#endif