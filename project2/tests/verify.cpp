/*
 * File:    verify.cpp
 * Author:  Joshua Barajas
 * Purpose: checks each Project 2 module on its own
 */

#include <algorithm>
#include <climits>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>
#include "AVLTree.h"
#include "Card.h"
#include "Hand.h"
#include "HashTable.h"
#include "Lobby.h"
#include "Odds.h"
#include "PlayerRecord.h"
#include "Sorts.h"
#include "Strategy.h"
using namespace std;

static int failures = 0;
static mt19937 rng(12345);      // fixed seed, same numbers every run

static void report(const string &name, bool ok, const string &detail) {
    cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << name << "  (" << detail << ")\n";
    if (!ok) ++failures;
}

// 1. hash table against std::map
static void testHashTable() {
    cout << "\n1. Hash table\n";

    HashTable<int> table;
    map<int, int> expect;
    for (int i = 0; i < 100000; ++i) {
        int k = 400 + static_cast<int>(rng() % 2000);
        int v = static_cast<int>(rng() % 1000000);
        table.insert(k, v);
        expect[k] = v;
    }
    bool ok = (table.size() == static_cast<int>(expect.size()));
    for (map<int, int>::const_iterator it = expect.begin(); it != expect.end(); ++it) {
        int got = -1;
        if (!table.find(it->first, got) || got != it->second) ok = false;
    }
    int dummy = 0;
    if (table.find(5, dummy) || table.find(99999, dummy)) ok = false;
    report("matches std::map", ok, "100000 inserts, " + to_string(expect.size()) + " distinct keys, all found");

    // the real strategy keys: totals 4..21, dealer 2..11
    cout << "\n   Spread of the 180 strategy keys (total * 100 + dealer card)\n";
    cout << "   buckets   load factor   longest chain\n";
    int sizes[] = {7, 16, 31, 61, 127, 257};
    for (int i = 0; i < 6; ++i) {
        HashTable<char> t(sizes[i]);
        for (int total = 4; total <= 21; ++total) {
            for (int up = 2; up <= 11; ++up) t.insert(total * 100 + up, 'H');
        }
        cout << "   " << setw(7) << t.bucketCount() << setw(14) << fixed << setprecision(2)
             << t.loadFactor() << setw(15) << t.longestChain() << '\n';
    }
}

// 2. strategy lookups go through the hash table
struct Case {
    int a, b, up;
    char want;
};

static void testStrategy() {
    cout << "\n2. Strategy lookups (hash table inside Strategy)\n";
    Strategy s;
    Case cases[] = {
        {10, 6, 10, 'h'}, {10, 6, 6, 's'}, {1, 7, 6, 'd'}, {1, 7, 9, 'h'},
        {8, 8, 10, 'p'}, {5, 5, 6, 'd'}, {9, 9, 7, 's'}, {10, 10, 6, 's'},
        {1, 1, 10, 'p'}, {6, 5, 6, 'd'}
    };
    int passed = 0;
    int total = static_cast<int>(sizeof(cases) / sizeof(cases[0]));
    for (int i = 0; i < total; ++i) {
        Hand h(10);
        h.add(Card(cases[i].a));
        h.add(Card(cases[i].b));
        char got = s.advise(h, cases[i].up, true, h.canSplit());
        bool ok = (got == cases[i].want);
        if (ok) ++passed;
        cout << "   " << setw(9) << h.show() << " vs " << setw(2) << cases[i].up << " -> "
             << setw(11) << Strategy::actionName(got) << (ok ? "  ok" : "  WRONG") << '\n';
    }
    report("basic strategy answers", passed == total, to_string(passed) + " of " + to_string(total) + " hands");
}

// 3. recursion
static int brute(const vector<int> &v) {
    int base = 0;
    int aces = 0;
    for (size_t i = 0; i < v.size(); ++i) {
        base += v[i];
        if (v[i] == 1) ++aces;
    }
    int best = base;
    for (int k = 1; k <= aces; ++k) {
        if (base + 10 * k <= 21) best = base + 10 * k;
    }
    return best;
}

static void testRecursion() {
    cout << "\n3. Recursion\n";

    long checked = 0;
    bool ok = true;
    for (int len = 1; len <= 5; ++len) {
        vector<int> v(len, 1);
        while (true) {
            ++checked;
            if (bestTotal(v, 0, 0) != brute(v)) ok = false;
            int i = len - 1;
            while (i >= 0 && v[i] == 10) v[i--] = 1;
            if (i < 0) break;
            v[i]++;
        }
    }
    report("bestTotal against a loop", ok, to_string(checked) + " hands of 1 to 5 cards");

    cout << "\n   Dealer bust chance, fresh 6 deck shoe, recursion vs 200000 simulated dealers\n";
    cout << "   upcard   recursion   simulation\n";
    bool close = true;
    for (int up = 2; up <= 11; ++up) {
        int left[11] = {0};
        for (int v = 1; v <= 9; ++v) left[v] = 24;
        left[10] = 96;
        int v = (up == 11) ? 1 : up;
        left[v]--;
        int cards = 6 * 52 - 1;
        int work[11];
        for (int i = 0; i <= 10; ++i) work[i] = left[i];
        double exact = (up == 11) ? dealerBustChance(11, true, work, cards)
                                  : dealerBustChance(up, false, work, cards);

        int busts = 0;
        const int trials = 200000;
        for (int t = 0; t < trials; ++t) {
            int shoe[11];
            for (int i = 0; i <= 10; ++i) shoe[i] = left[i];
            int n = cards;
            int total = (up == 11) ? 11 : up;
            bool soft = (up == 11);
            while (total < 17) {
                int r = static_cast<int>(rng() % n);
                int c = 1;
                while (r >= shoe[c]) r -= shoe[c++];
                shoe[c]--;
                --n;
                if (c == 1 && total + 11 <= 21) { total += 11; soft = true; }
                else total += c;
                if (total > 21 && soft) { total -= 10; soft = false; }
            }
            if (total > 21) ++busts;
        }
        double sim = 100.0 * busts / trials;
        if (fabs(sim - exact * 100) > 0.6) close = false;
        cout << "   " << setw(6) << (up == 11 ? string("A") : to_string(up)) << setw(11)
             << fixed << setprecision(2) << exact * 100 << "%" << setw(11) << sim << "%\n";
    }
    report("recursion matches simulation", close, "every upcard within 0.6 points");
}

// 4. sorts
struct Tagged {
    int key;
    int id;
    bool operator<(const Tagged &o) const { return key < o.key; }
};

static void testSorts() {
    cout << "\n4. Sorts\n";

    bool ok = true;
    for (int round = 0; round < 3000; ++round) {
        int n = static_cast<int>(rng() % 60);
        int range = (round % 3 == 0) ? 3 : 1000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = static_cast<int>(rng() % range);
        vector<int> m(a), q(a), want(a);
        mergeSort(m);
        quickSort(q);
        sort(want.begin(), want.end());
        if (m != want || q != want) ok = false;
    }
    report("random arrays against std::sort", ok, "3000 arrays, sizes 0 to 59, many repeats");

    vector<int> up(100000), down(100000), same(100000, 7);
    for (int i = 0; i < 100000; ++i) {
        up[i] = i;
        down[i] = 100000 - i;
    }
    vector<int> up2(up), down2(down), same2(same);
    mergeSort(up);
    quickSort(up2);
    mergeSort(down);
    quickSort(down2);
    mergeSort(same);
    quickSort(same2);
    bool shapes = is_sorted(up.begin(), up.end()) && is_sorted(up2.begin(), up2.end()) &&
                  is_sorted(down.begin(), down.end()) && is_sorted(down2.begin(), down2.end()) &&
                  is_sorted(same.begin(), same.end()) && is_sorted(same2.begin(), same2.end());
    report("sorted, reversed, all equal", shapes, "100000 numbers each, both sorts");

    vector<Tagged> t;
    for (int i = 0; i < 5000; ++i) t.push_back(Tagged{static_cast<int>(rng() % 10), i});
    mergeSort(t);
    bool stable = true;
    for (size_t i = 1; i < t.size(); ++i) {
        if (t[i - 1].key > t[i].key) stable = false;
        if (t[i - 1].key == t[i].key && t[i - 1].id > t[i].id) stable = false;
    }
    report("merge sort is stable", stable, "5000 items, 10 keys, ties keep their order");
}

// 5. AVL tree against std::set
static void testAVL() {
    cout << "\n5. AVL tree\n";

    bool ok = true;
    int ops = 0;
    for (int round = 0; round < 200; ++round) {
        AVLTree<int> tree;
        set<int> expect;
        for (int i = 0; i < 2000; ++i) {
            int v = static_cast<int>(rng() % 500);
            ++ops;
            if (rng() % 3 != 0) {
                if (tree.insert(v) != expect.insert(v).second) ok = false;
            } else {
                if (tree.remove(v) != (expect.erase(v) > 0)) ok = false;
            }
        }
        vector<int> got;
        tree.collect(got);
        if (got != vector<int>(expect.begin(), expect.end()) || !tree.isValid()) ok = false;
    }
    report("matches std::set, stays balanced", ok, to_string(ops) + " random inserts and removes");

    AVLTree<PlayerRecord> board;
    board.insert(PlayerRecord("Ann", 50, 10));
    board.insert(PlayerRecord("Bob", 50, 12));     // same net, different name
    board.insert(PlayerRecord("Ann", 50, 99));     // same net and name
    report("PlayerRecord tie breaker", board.size() == 2, "equal net kept both names, exact repeat ignored");

    cout << "\n   Height after inserting 1, 2, 3, ... N in order (worst case for a plain BST)\n";
    cout << "   N          height   limit 1.44*log2(N+2)   rotations   valid\n";
    int counts[] = {1000, 10000, 100000};
    for (int i = 0; i < 3; ++i) {
        AVLTree<int> t;
        for (int v = 0; v < counts[i]; ++v) t.insert(v);
        double limit = 1.44 * log2(counts[i] + 2.0);
        cout << "   " << setw(7) << counts[i] << setw(10) << t.height() << setw(18) << fixed
             << setprecision(1) << limit << setw(16) << t.rotationCount()
             << setw(8) << (t.isValid() ? "yes" : "no") << '\n';
    }
}

// 6. graph against Floyd-Warshall
static void testGraph() {
    cout << "\n6. Graph (casino floor)\n";

    long pairs = 0;
    bool ok = true;
    for (int round = 0; round < 500; ++round) {
        int n = 2 + static_cast<int>(rng() % 12);
        Lobby lobby;
        vector<bool> open(n);
        vector<vector<int> > dist(n, vector<int>(n, INT_MAX / 4));
        vector<vector<int> > hops(n, vector<int>(n, INT_MAX / 4));
        for (int i = 0; i < n; ++i) {
            open[i] = (rng() % 4 == 0);
            lobby.addRoom("r" + to_string(i), open[i]);
            dist[i][i] = 0;
            hops[i][i] = 0;
        }
        int edges = static_cast<int>(rng() % (2 * n));
        for (int e = 0; e < edges; ++e) {
            int a = static_cast<int>(rng() % n);
            int b = static_cast<int>(rng() % n);
            if (a == b) continue;
            int d = 1 + static_cast<int>(rng() % 9);
            lobby.addPath(a, b, d);
            dist[a][b] = dist[b][a] = min(dist[a][b], d);
            hops[a][b] = hops[b][a] = 1;
        }
        for (int k = 0; k < n; ++k) {
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                    hops[i][j] = min(hops[i][j], hops[i][k] + hops[k][j]);
                }
            }
        }
        for (int a = 0; a < n; ++a) {
            for (int b = 0; b < n; ++b) {
                vector<int> path;
                int got = lobby.shortestRoute(a, b, path);
                int want = (dist[a][b] >= INT_MAX / 4) ? -1 : dist[a][b];
                if (got != want) ok = false;
                ++pairs;
            }
            int best = INT_MAX / 4;
            for (int b = 0; b < n; ++b) {
                if (open[b]) best = min(best, hops[a][b]);
            }
            int near = lobby.nearestOpen(a);
            if (best >= INT_MAX / 4) {
                if (near != -1) ok = false;
            } else if (near < 0 || !open[near] || hops[a][near] != best) {
                ok = false;
            }
        }
    }
    report("Dijkstra and BFS against Floyd-Warshall", ok, "500 random graphs, " + to_string(pairs) + " room pairs");

    Lobby floor;
    floor.buildCasino();
    cout << "\n   " << floor.rooms() << " rooms, " << floor.paths() << " paths\n";
    cout << "   Shortest walk from the Entrance to every room\n";
    for (int room = 0; room < floor.rooms(); ++room) {
        vector<int> path;
        int d = floor.shortestRoute(0, room, path);
        cout << "   " << left << setw(12) << floor.nameOf(room) << right << setw(3) << d << "  ";
        for (size_t i = 0; i < path.size(); ++i) {
            cout << (i ? " > " : "") << floor.nameOf(path[i]);
        }
        cout << '\n';
    }
    cout << "   Nearest open table by fewest rooms passed\n";
    for (int room = 0; room < floor.rooms(); ++room) {
        cout << "   from " << left << setw(12) << floor.nameOf(room) << right << " -> "
             << floor.nameOf(floor.nearestOpen(room)) << '\n';
    }
}

int main() {
    cout << "Project 2 verification\n======================\n";
    testHashTable();
    testStrategy();
    testRecursion();
    testSorts();
    testAVL();
    testGraph();

    cout << "\n";
    if (failures == 0) cout << "All checks passed.\n";
    else cout << failures << " check(s) FAILED.\n";
    return failures == 0 ? 0 : 1;
}