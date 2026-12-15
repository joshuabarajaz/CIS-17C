/*
 * File:    Lobby.h
 * Author:  Joshua Barajas
 * Purpose: casino floor as a graph (adjacency list)
 */

#ifndef LOBBY_H
#define LOBBY_H

#include <string>
#include <vector>

struct Edge {
    int to;
    int dist;       // steps between rooms
};

class Lobby {
private:
    std::vector<std::string> names;             // room names
    std::vector<bool> open;                     // table has a seat
    std::vector<std::vector<Edge> > adj;        // adjacency list

public:
    int addRoom(const std::string &name, bool hasOpenSeat);
    void addPath(int a, int b, int dist);       // two way
    void buildCasino();                         // the floor used by the game

    int rooms() const { return static_cast<int>(names.size()); }
    const std::string &nameOf(int room) const { return names[room]; }
    bool hasOpenSeat(int room) const { return open[room]; }
    int paths() const;                          // edge count

    // BFS: nearest room with an open seat by hops, -1 if none
    int nearestOpen(int from) const;

    // Dijkstra: shortest distance, fills path with room numbers
    int shortestRoute(int from, int to, std::vector<int> &path) const;

    void print() const;                         // list each room's neighbors
};

#endif