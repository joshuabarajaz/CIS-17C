/*
 * File:    Dealer.h
 * Author:  Joshua Barajas
 * Purpose: house player, stands on all 17s
 */

#ifndef DEALER_H
#define DEALER_H

#include "Participant.h"
#include "Hand.h"

class Dealer : public Participant {
private:
    Hand hand;
public:
    Dealer() : Participant("Dealer") {}

    Hand &getHand() { return hand; }
    const Hand &getHand() const { return hand; }

    // house rule: hit below 17
    bool shouldHit() const { return hand.total() < 17; }
    int upValue() const { return hand.upCard().upValue(); }
    bool showsAce() const { return hand.upCard().isAce(); }
    void reset() { hand = Hand(); }

    std::string role() const override { return "dealer"; }
    std::string describe() const override {
        return "Dealer (stands on all 17s)";
    }
};

#endif