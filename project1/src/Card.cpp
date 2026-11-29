/*
 * File:    Card.cpp
 * Author:  Joshua Barajas
 * Purpose: card values, names, and comparisons
 */

#include "Card.h"

Card::Card(int r, Suit s) : rank(r), suit(s) {}

int Card::value() const {
    if (rank >= 10) return 10;   // ten, jack, queen, king
    return rank;                 // ace counts one here
}