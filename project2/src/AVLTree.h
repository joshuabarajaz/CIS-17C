/*
 * File:    AVLTree.h
 * Author:  Joshua Barajas
 * Purpose: self balancing binary search tree, needs operator< on T
 */

#ifndef AVLTREE_H
#define AVLTREE_H

#include <algorithm>
#include <vector>

template <typename T>
class AVLTree {
private:
    struct Node {
        T data;
        Node *left;
        Node *right;
        int height;     // leaf = 1, null = 0
        Node(const T &d) : data(d), left(nullptr), right(nullptr), height(1) {}
    };

    Node *root;
    int count;
    int rotations;      // how many rotations so far

    static int heightOf(Node *n) { return n ? n->height : 0; }
    // right minus left, so left heavy is negative
    static int balanceOf(Node *n) { return n ? heightOf(n->right) - heightOf(n->left) : 0; }
    static void update(Node *n) { n->height = 1 + std::max(heightOf(n->left), heightOf(n->right)); }

    Node *rotateRight(Node *y);     // fixes left-left
    Node *rotateLeft(Node *x);      // fixes right-right
    Node *rebalance(Node *n);       // picks the right rotation

    Node *insertAt(Node *n, const T &v, bool &added);
    Node *removeAt(Node *n, const T &v, bool &removed);
    static Node *minNode(Node *n);
    void collectAt(Node *n, std::vector<T> &out) const;
    bool shapeOk(Node *n) const;
    void freeAt(Node *n);

    // copying is not needed, so it is blocked
    AVLTree(const AVLTree &) = delete;
    AVLTree &operator=(const AVLTree &) = delete;
public:
    AVLTree() : root(nullptr), count(0), rotations(0) {}
    ~AVLTree() { freeAt(root); }

    bool insert(const T &v);        // false if already there
    bool remove(const T &v);        // false if not found
    bool contains(const T &v) const;

    int size() const { return count; }
    int height() const { return heightOf(root); }
    int rotationCount() const { return rotations; }

    void collect(std::vector<T> &out) const;    // in order, smallest first
    bool isValid() const;           // order, heights and balance all good
};

template <typename T>
typename AVLTree<T>::Node *AVLTree<T>::rotateRight(Node *y) {
    Node *x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);      // y is lower now, so first
    update(x);
    rotations++;
    return x;
}

template <typename T>
typename AVLTree<T>::Node *AVLTree<T>::rotateLeft(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    rotations++;
    return y;
}

template <typename T>
typename AVLTree<T>::Node *AVLTree<T>::rebalance(Node *n) {
    update(n);
    int b = balanceOf(n);

    if (b < -1) {                               // left heavy
        if (balanceOf(n->left) > 0) n->left = rotateLeft(n->left);    // left-right
        return rotateRight(n);
    }
    if (b > 1) {                                // right heavy
        if (balanceOf(n->right) < 0) n->right = rotateRight(n->right);// right-left
        return rotateLeft(n);
    }
    return n;
}

template <typename T>
typename AVLTree<T>::Node *AVLTree<T>::insertAt(Node *n, const T &v, bool &added) {
    if (!n) {
        added = true;
        return new Node(v);
    }
    if (v < n->data) n->left = insertAt(n->left, v, added);
    else if (n->data < v) n->right = insertAt(n->right, v, added);
    else return n;                  // duplicate, ignore
    return rebalance(n);            // fix on the way back up
}

template <typename T>
typename AVLTree<T>::Node *AVLTree<T>::minNode(Node *n) {
    while (n->left) n = n->left;
    return n;
}

template <typename T>
typename AVLTree<T>::Node *AVLTree<T>::removeAt(Node *n, const T &v, bool &removed) {
    if (!n) return nullptr;

    if (v < n->data) {
        n->left = removeAt(n->left, v, removed);
    } else if (n->data < v) {
        n->right = removeAt(n->right, v, removed);
    } else {
        removed = true;
        if (!n->left || !n->right) {            // 0 or 1 child
            Node *child = n->left ? n->left : n->right;
            delete n;
            return child;
        }
        // 2 children: copy the in-order successor, then delete it
        Node *s = minNode(n->right);
        n->data = s->data;
        bool dummy = false;
        n->right = removeAt(n->right, s->data, dummy);
    }
    return rebalance(n);
}

template <typename T>
void AVLTree<T>::collectAt(Node *n, std::vector<T> &out) const {
    if (!n) return;
    collectAt(n->left, out);
    out.push_back(n->data);
    collectAt(n->right, out);
}

template <typename T>
bool AVLTree<T>::shapeOk(Node *n) const {
    if (!n) return true;
    int expect = 1 + std::max(heightOf(n->left), heightOf(n->right));
    if (n->height != expect) return false;
    if (balanceOf(n) < -1 || balanceOf(n) > 1) return false;
    return shapeOk(n->left) && shapeOk(n->right);
}

template <typename T>
void AVLTree<T>::freeAt(Node *n) {
    if (!n) return;
    freeAt(n->left);
    freeAt(n->right);
    delete n;
}

template <typename T>
bool AVLTree<T>::insert(const T &v) {
    bool added = false;
    root = insertAt(root, v, added);
    if (added) count++;
    return added;
}

template <typename T>
bool AVLTree<T>::remove(const T &v) {
    bool removed = false;
    root = removeAt(root, v, removed);
    if (removed) count--;
    return removed;
}

template <typename T>
bool AVLTree<T>::contains(const T &v) const {
    Node *n = root;
    while (n) {
        if (v < n->data) n = n->left;
        else if (n->data < v) n = n->right;
        else return true;
    }
    return false;
}

template <typename T>
void AVLTree<T>::collect(std::vector<T> &out) const {
    collectAt(root, out);
}

template <typename T>
bool AVLTree<T>::isValid() const {
    // strictly increasing in order means a valid search tree
    std::vector<T> items;
    collect(items);
    for (size_t i = 1; i < items.size(); ++i) {
        if (!(items[i - 1] < items[i])) return false;
    }
    return shapeOk(root) && static_cast<int>(items.size()) == count;
}

#endif