/*
 * File:    Strategy.cpp
 * Author:  Joshua Barajas
 * Purpose: multi-deck basic strategy, dealer stands 17
 */

#include "Strategy.h"
#include <cctype>

void Strategy::fillRow(Table &t, int total, const std::string &row) {
    // row[0] is dealer 2, row[9] is ace
    for (int i = 0; i < 10; ++i) {
        t[std::make_pair(total, i + 2)] = row[i];
    }
}

Strategy::Strategy() {
    // hard totals, dealer 2 3 4 5 6 7 8 9 T A
    for (int t = 4; t <= 8; ++t) fillRow(hard, t, "HHHHHHHHHH");
    fillRow(hard, 9,  "HDDDDHHHHH");
    fillRow(hard, 10, "DDDDDDDDHH");
    fillRow(hard, 11, "DDDDDDDDDH");
    fillRow(hard, 12, "HHSSSHHHHH");
    for (int t = 13; t <= 16; ++t) fillRow(hard, t, "SSSSSHHHHH");
    for (int t = 17; t <= 21; ++t) fillRow(hard, t, "SSSSSSSSSS");

    // soft totals, ace counted as 11
    fillRow(soft, 12, "HHHHHHHHHH");
    fillRow(soft, 13, "HHHDDHHHHH");
    fillRow(soft, 14, "HHHDDHHHHH");
    fillRow(soft, 15, "HHDDDHHHHH");
    fillRow(soft, 16, "HHDDDHHHHH");
    fillRow(soft, 17, "HDDDDHHHHH");
    fillRow(soft, 18, "SXXXXSSHHH");
    for (int t = 19; t <= 21; ++t) fillRow(soft, t, "SSSSSSSSSS");

    // pairs, keyed by single card value
    fillRow(pairs, 2,  "PPPPPPHHHH");
    fillRow(pairs, 3,  "PPPPPPHHHH");
    fillRow(pairs, 4,  "HHHPPHHHHH");
    fillRow(pairs, 5,  "DDDDDDDDHH");
    fillRow(pairs, 6,  "PPPPPHHHHH");
    fillRow(pairs, 7,  "PPPPPPHHHH");
    fillRow(pairs, 8,  "PPPPPPPPPP");
    fillRow(pairs, 9,  "PPPPPSPPSS");
    fillRow(pairs, 10, "SSSSSSSSSS");
    fillRow(pairs, 11, "PPPPPPPPPP");
}

char Strategy::advise(const Hand &h, int dealerUp, bool canDouble, bool canSplit) const {
    Table::const_iterator it;

    // splitting is checked first
    if (canSplit) {
        it = pairs.find(std::make_pair(h.pairValue(), dealerUp));
        if (it != pairs.end() && it->second == 'P') return 'p';
    }

    int t = h.total();
    if (t >= 21) return 's';

    char a = (t >= 17) ? 'S' : 'H';     // safe default
    const Table &table = h.isSoft() ? soft : hard;
    it = table.find(std::make_pair(t, dealerUp));
    if (it != table.end()) a = it->second;

    // fall back when doubling is blocked
    if (a == 'D') return canDouble ? 'd' : 'h';
    if (a == 'X') return canDouble ? 'd' : 's';
    return static_cast<char>(std::tolower(a));
}

std::string Strategy::actionName(char a) {
    switch (a) {
        case 'h': return "hit";
        case 's': return "stand";
        case 'd': return "double down";
        case 'p': return "split";
    }
    return "unknown";
}