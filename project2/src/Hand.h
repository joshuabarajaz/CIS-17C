/*
 * File:    Hand.h
 * Author:  Joshua Barajas
 * Purpose: cards in one hand plus its bet
 */

#ifndef HAND_H
#define HAND_H

#include <list>
#include <string>
#include "Card.h"

class Hand {
private:
    std::list<Card> cards;
    int bet;
    bool doubled;
    bool stood;
    bool fromSplit;  // split hands cannot be blackjack
    bool splitAces;    // split aces get one card

    int hardTotal() const;  // every ace counted as 1

public:
    typedef std::list<Card>::const_iterator const_iterator;

    Hand(int b = 0, bool split = false);

    void add(const Card &c) { cards.push_back(c); }
    Card removeSecond();  // used when splitting
    std::list<Card> takeCards();// empties the hand

    int total() const;
    bool isSoft() const;
    bool isBust() const { return total() > 21; }
    bool isBlackjack() const;
    bool canSplit() const;
    int pairValue() const;          // split card, ace = 11
    int size() const { return static_cast<int>(cards.size()); }

    const Card &upCard() const { return cards.front(); }
    const Card &holeCard() const;
    int getBet() const { return bet; }
    void doubleBet() { bet *= 2; doubled = true; }
    bool isDoubled() const { return doubled; }

    void stand() { stood = true; }
    bool isStood() const { return stood; }

    void markSplit(bool aces) { fromSplit = true; splitAces = aces; }
    bool isFromSplit() const { return fromSplit; }
    bool isSplitAces() const { return splitAces; }

    std::string show(bool hideHole = false) const;

    const_iterator begin() const { return cards.begin(); }
    const_iterator end() const { return cards.end(); }
};

#endif