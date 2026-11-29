/*
 * File:    Card.h
 * Author:  Joshua Barajas
 */

#ifndef CARD_H
#define CARD_H

#include <string>

enum class Suit { Clubs, Diamonds, Hearts, Spades };

class Card {
private:
    int rank;   //1, 2, 3, ... king etc
    Suit suit;
public:
    Card(int r = 1, Suit s = Suit::Spades);

    int getRank() const { return rank; }
    Suit getSuit() const { return suit; }
    bool isAce() const { return rank == 1; }

    int value() const;   // blackjack value, ace = 1
    int upValue() const;  // value with ace = 11
    int hiLo() const;   // card counting tag

    std::string rankStr() const;
    std::string suitStr() const;
    std::string toString() const;

    // needed for sets and sorting
    bool operator<(const Card &o) const;
    bool operator==(const Card &o) const;
};

#endif