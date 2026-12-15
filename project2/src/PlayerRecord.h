/*
 * File:    PlayerRecord.h
 * Author:  Joshua Barajas
 * Purpose: one leaderboard entry, stored in the AVL tree
 */

#ifndef PLAYERRECORD_H
#define PLAYERRECORD_H

#include <string>

struct PlayerRecord {
    std::string name;
    int net;        // bankroll change
    int hands;

    PlayerRecord(const std::string &n = "", int nt = 0, int h = 0)
        : name(n), net(nt), hands(h) {}

    // the tree ignores duplicates, so name breaks ties
    bool operator<(const PlayerRecord &o) const {
        if (net != o.net) return net < o.net;
        return name < o.name;
    }
    bool operator==(const PlayerRecord &o) const {
        return net == o.net && name == o.name;
    }
};

#endif