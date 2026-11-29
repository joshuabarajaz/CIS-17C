/*
 * File:    Hand.cpp
 * Author:  Joshua Barajas
 * Purpose: totals, soft hands, splits, display
 */

#include "Hand.h"
#include <algorithm>   
#include <numeric>     
#include <iterator>  
#include <stdexcept> 

Hand::Hand(int b, bool split)
    : bet(b), doubled(false), stood(false), fromSplit(split), splitAces(false) {}

int Hand::hardTotal() const {
    // sum every card, aces as 1
    return std::accumulate(cards.begin(), cards.end(), 0,
        [](int sum, const Card &c) { return sum + c.value(); });
}

int Hand::total() const {
    int hard = hardTotal();
    long aces = std::count_if(cards.begin(), cards.end(),
        [](const Card &c) { return c.isAce(); });
    // one ace may count as 11
    if (aces > 0 && hard + 10 <= 21) return hard + 10;
    return hard;
}

bool Hand::isSoft() const {
    bool hasAce = std::find_if(cards.begin(), cards.end(),
        [](const Card &c) { return c.isAce(); }) != cards.end();
    return hasAce && hardTotal() + 10 <= 21;
}

bool Hand::isBlackjack() const {
    return cards.size() == 2 && total() == 21 && !fromSplit;
}

bool Hand::canSplit() const {
    if (cards.size() != 2) return false;
    return cards.front().value() == cards.back().value();
}

int Hand::pairValue() const {
    if (cards.empty()) return 0;
    return cards.front().upValue();   // ace pair = 11
}

const Card &Hand::holeCard() const {
    if (cards.size() < 2) throw std::logic_error("no hole card");
    return *std::next(cards.begin());   // second card
}

Card Hand::removeSecond() {
    Card c = cards.back();
    cards.pop_back();
    return c;
}

std::list<Card> Hand::takeCards() {
    std::list<Card> out;
    out.splice(out.end(), cards);   // move all, no copies
    return out;
}

std::string Hand::show(bool hideHole) const {
    std::string out;
    int i = 0;
    std::for_each(cards.begin(), cards.end(), [&](const Card &c) {
        out += (hideHole && i == 1) ? "[??]" : c.toString();
        ++i;
    });
    if (!hideHole) {
        out += " (" + std::to_string(total());
        if (isSoft()) out += " soft";
        out += ")";
    }
    return out;
}