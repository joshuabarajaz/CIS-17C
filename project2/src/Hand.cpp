/*
 * File:    Hand.cpp
 * Author:  Joshua Barajas
 * Purpose: totals, soft hands, splits, display
 */

#include "Hand.h"
#include "Odds.h"
#include <vector>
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
    // card values with aces as 1, then the recursion picks 1 or 11
    std::vector<int> vals;
    for (const Card &c : cards) vals.push_back(c.value());
    return bestTotal(vals, 0, 0);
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