/*
 * File:    Sorts.h
 * Author:  Joshua Barajas
 * Purpose: recursive sorts, need operator< on T
 */

#ifndef SORTS_H
#define SORTS_H

#include <utility>
#include <vector>

// merge sort, O(N log N), stable, uses a temp vector
template <typename T>
void mergeSort(std::vector<T> &a);

// quicksort, O(N log N) average, O(N^2) worst, not stable
template <typename T>
void quickSort(std::vector<T> &a);

// helpers below, not meant to be called directly

template <typename T>
void mergeSortRec(std::vector<T> &a, std::vector<T> &tmp, int lo, int hi) {
    if (lo >= hi) return;               // 0 or 1 items is sorted

    int mid = lo + (hi - lo) / 2;
    mergeSortRec(a, tmp, lo, mid);      // left half
    mergeSortRec(a, tmp, mid + 1, hi);  // right half

    // merge the two sorted halves into tmp
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        if (a[j] < a[i]) tmp[k++] = a[j++];
        else tmp[k++] = a[i++];         // ties take the left, so stable
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi) tmp[k++] = a[j++];

    for (k = lo; k <= hi; ++k) a[k] = tmp[k];
}

// hoare partition, returns the split point
template <typename T>
int partitionRange(std::vector<T> &a, int lo, int hi) {
    T pivot = a[lo + (hi - lo) / 2];    // middle pivot, fine on sorted data
    int i = lo - 1;
    int j = hi + 1;
    while (true) {
        do { ++i; } while (a[i] < pivot);
        do { --j; } while (pivot < a[j]);
        if (i >= j) return j;
        std::swap(a[i], a[j]);
    }
}

template <typename T>
void quickSortRec(std::vector<T> &a, int lo, int hi) {
    if (lo >= hi) return;
    int p = partitionRange(a, lo, hi);
    quickSortRec(a, lo, p);
    quickSortRec(a, p + 1, hi);
}

template <typename T>
void mergeSort(std::vector<T> &a) {
    if (a.size() < 2) return;
    std::vector<T> tmp(a);
    mergeSortRec(a, tmp, 0, static_cast<int>(a.size()) - 1);
}

template <typename T>
void quickSort(std::vector<T> &a) {
    if (a.size() < 2) return;
    quickSortRec(a, 0, static_cast<int>(a.size()) - 1);
}

#endif