/*
 * File:    Odds.h
 * Author:  Joshua Barajas
 * Purpose: recursive hand math
 */

#ifndef ODDS_H
#define ODDS_H

#include <vector>

// best total for card values (ace = 1), ace may count as 11
// i is the index being looked at, sum is the total so far
int bestTotal(const std::vector<int> &vals, int i, int sum);

// chance the dealer busts starting from total
// left[v] = cards of value v still in the shoe, v = 1..10 (10 = ten cards)
// soft is true while an ace is counted as 11
double dealerBustChance(int total, bool soft, int left[11], int cardsLeft);

#endif