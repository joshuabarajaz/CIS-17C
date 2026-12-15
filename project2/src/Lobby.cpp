/*
 * File:    Lobby.cpp
 * Author:  Joshua Barajas
 * Purpose: casino floor as a graph
 */

#include "Lobby.h"
#include <climits>
#include <iostream>
#include <queue>
#include <algorithm>

int Lobby::addRoom(const std::string &name, bool hasOpenSeat) {
    names.push_back(name);
    open.push_back(hasOpenSeat);
    adj.push_back(std::vector<Edge>());
    return rooms() - 1;
}

void Lobby::addPath(int a, int b, int dist) {
    Edge toB = {b, dist};
    Edge toA = {a, dist};
    adj[a].push_back(toB);
    adj[b].push_back(toA);
}

int Lobby::paths() const {
    int total = 0;
    for (size_t i = 0; i < adj.size(); ++i) total += static_cast<int>(adj[i].size());
    return total / 2;       // each path is stored twice
}

void Lobby::buildCasino() {
    int entrance = addRoom("Entrance", false);
    int cashier = addRoom("Cashier", false);
    int slots = addRoom("Slot Hall", false);
    int bar = addRoom("Lobby Bar", false);
    int pitA = addRoom("Pit A", false);         // full
    int pitB = addRoom("Pit B", true);
    int high = addRoom("High Roller", true);
    int poker = addRoom("Poker Room", false);
    int buffet = addRoom("Buffet", false);

    addPath(entrance, cashier, 2);
    addPath(entrance, slots, 4);
    addPath(entrance, bar, 5);
    addPath(cashier, pitA, 3);
    addPath(slots, pitA, 3);
    addPath(slots, poker, 6);
    addPath(bar, poker, 4);
    addPath(bar, buffet, 3);
    addPath(pitA, pitB, 2);
    addPath(pitA, high, 7);
    addPath(pitB, high, 3);
    addPath(poker, high, 2);
    addPath(buffet, poker, 5);
}

int Lobby::nearestOpen(int from) const {
    if (from < 0 || from >= rooms()) return -1;

    std::vector<bool> seen(rooms(), false);
    std::queue<int> q;
    q.push(from);
    seen[from] = true;

    while (!q.empty()) {
        int room = q.front();
        q.pop();
        if (open[room]) return room;           // first one found is fewest hops

        for (size_t i = 0; i < adj[room].size(); ++i) {
            int next = adj[room][i].to;
            if (!seen[next]) {
                seen[next] = true;
                q.push(next);
            }
        }
    }
    return -1;
}

int Lobby::shortestRoute(int from, int to, std::vector<int> &path) const {
    path.clear();
    if (from < 0 || to < 0 || from >= rooms() || to >= rooms()) return -1;

    typedef std::pair<int, int> Item;           // (distance, room)
    std::vector<int> dist(rooms(), INT_MAX);
    std::vector<int> prev(rooms(), -1);
    std::priority_queue<Item, std::vector<Item>, std::greater<Item> > pq;

    dist[from] = 0;
    pq.push(Item(0, from));

    while (!pq.empty()) {
        Item top = pq.top();
        pq.pop();
        int room = top.second;
        if (top.first > dist[room]) continue;   // old entry, skip

        for (size_t i = 0; i < adj[room].size(); ++i) {
            const Edge &e = adj[room][i];
            int d = dist[room] + e.dist;
            if (d < dist[e.to]) {
                dist[e.to] = d;
                prev[e.to] = room;
                pq.push(Item(d, e.to));
            }
        }
    }

    if (dist[to] == INT_MAX) return -1;         // no way there

    // walk back from the goal, then flip
    for (int r = to; r != -1; r = prev[r]) path.push_back(r);
    std::reverse(path.begin(), path.end());
    return dist[to];
}

void Lobby::print() const {
    for (int i = 0; i < rooms(); ++i) {
        std::cout << "  " << names[i] << (open[i] ? " (open seat)" : "") << " ->";
        for (size_t j = 0; j < adj[i].size(); ++j) {
            std::cout << ' ' << names[adj[i][j].to] << '(' << adj[i][j].dist << ')';
        }
        std::cout << '\n';
    }
}