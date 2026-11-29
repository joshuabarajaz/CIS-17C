/*
 * File:    Player.cpp
 * Author:  Joshua Barajas
 * Purpose: bankroll and betting for a player
 */

#include "Player.h"

Player::Player(const std::string &n, int bank, bool isBot)
    : Participant(n), bankroll(bank), startBank(bank), bot(isBot), insurance(0) {
    stats.peak = bank;
}

void Player::adjust(int amount) {
    bankroll += amount;
    if (bankroll > stats.peak) stats.peak = bankroll;   // track high water
}

bool Player::placeBet(int amount) {
    if (amount <= 0 || amount > bankroll) return false;
    bankroll -= amount;
    hands.clear();
    hands.push_back(Hand(amount));
    return true;
}

std::string Player::describe() const {
    return name + " (" + role() + ") $" + std::to_string(bankroll);
}