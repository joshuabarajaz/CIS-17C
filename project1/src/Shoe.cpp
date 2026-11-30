/*
File: Shoe.cpp
Author: Joshua Barajas
*/

#include "Shoe.h"
#include <algorithm>
#include <stdexcept>

Shoe::Shoe(int decks, unsigned seed) : numDecks(decks), rng(seed) {
    build(); //loads cards in order
    shuffle(); //mix
}

void Shoe::build() {
    cards.clear();
    while (!discard.empty()) discard.pop();
    // one of every card per deck
    for (int d = 0; d < numDecks; ++d) {
        for (int s = 0; s < 4; ++s) {
            for (int r = 1; r <= 13; ++r) {
                cards.push_back(Card(r, static_cast<Suit>(s)));
            }
        }
    }
}

void Shoe::shuffle() {
    std::shuffle(cards.begin(), cards.end(), rng);
}
//note that shuffle only works with deque not a list
//deque can jump to rand positions where a list would have
//to walk there one card at a time

Card Shoe::deal() {
    if(cards.empty()) throw std::runtime_error("Shoe is empty");
    Card top = cards.front();
    cards.pop_front();
    return top;
}

void Shoe::discardCard(const Card &c) {
    discard.push(c);
}

void Shoe::reshuffle() {
    while(!discard.empty()) {
        cards.push_back(discard.top());
        discard.pop();
    }
    shuffle();
}

int Shoe::remaining() const {
    return static_cast<int>(cards.size());
}

int Shoe::discardCount() const {
    return static_cast<int>(discard.size());
}

bool Shoe::needsShuffle() const {
    // cut card at 75 percent dealt
    return remaining() < numDecks * 52 / 4;
}

void Shoe::configure(int decks) {
    numDecks = decks;
    build();
    shuffle();
}

double Shoe::decksLeft() const {
    double d = remaining() / 52.0;
    return d < 0.5 ? 0.5 : d;
}
