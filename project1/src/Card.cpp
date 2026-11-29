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

int Card::upValue() const {
    if(isAce()) return 11;
    return value();
}

int Card::hiLo() const { //card counting system
    int v = value();
    if(isAce() || v == 10) return -1; //high cards
    else if(v <= 6) return 1; //low cards
    return 0; //7 8 9 neutral
}

std::string Card::rankStr() const {
    switch (rank) {
        case 1: return "A";
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        default: return std::to_string(rank);
    }
}

std::string Card::suitStr() const {
    switch (suit) {
        case Suit::Clubs: return "c";
        case Suit::Diamonds: return "d";
        case Suit::Hearts: return "h";
        case Suit::Spades: return "s";
    }
    return "?";
}

std::string Card::toString() const {
    return "[" + rankStr() + suitStr() + "]";
}

bool Card::operator==(const Card &o) const {
    return rank == o.rank && suit == o.suit;
}

bool Card::operator<(const Card &o) const {
    if (rank != o.rank) return rank < o.rank; //if the ranks differ, ranks settle 
    return static_cast<int>(suit) < static_cast<int>(o.suit); //if ranks are the same, suit breaks tie
}