/*
 * File:    Player.h
 * Author:  Joshua Barajas
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <list>
#include <string>
#include "Participant.h"
#include "Hand.h"

// running totals for the stats screen
struct PlayerStats {
    int handsPlayed = 0;
    int wins = 0;
    int losses = 0;
    int pushes = 0;
    int blackjacks = 0;
    int busts = 0;
    int doubles = 0;
    int splits = 0;
    int peak = 0;
};

class Player : public Participant {
private:
    int bankroll;
    int startBank;
    bool bot;
    std::list<Hand> hands;  // more than one after splits
    int insurance;
    PlayerStats stats;
public:
    Player(const std::string &n = "", int bank = 0, bool isBot = false);

    bool isBot() const { return bot; }
    int getBankroll() const { return bankroll; }
    int net() const { return bankroll - startBank; }
    bool isBroke(int minBet) const { return bankroll < minBet; }

    void adjust(int amount);// add or remove chips
    bool placeBet(int amount);      // opens the first hand

    std::list<Hand> &getHands() { return hands; }
    const std::list<Hand> &getHands() const { return hands; }
    int handCount() const { return static_cast<int>(hands.size()); }
    void clearHands() { hands.clear(); }

    void setInsurance(int amt) { insurance = amt; }
    int getInsurance() const { return insurance; }

    PlayerStats &getStats() { return stats; }
    const PlayerStats &getStats() const { return stats; }

    std::string role() const override { return bot ? "bot" : "human"; }
    std::string describe() const override;
};

#endif