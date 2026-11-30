/*
File: Shoe.h
Author: Joshua Barajas
*/

#ifndef SHOE_H
#define SHOE_H

#include <deque>
#include <stack>
#include <random>
#include "Card.h"

class Shoe {
    private:
        std::deque<Card> cards;
        std::stack<Card> discard;
        int numDecks;
        std::mt19937 rng; //32 bit pseudo random number gen
    public:
        Shoe(int decks = 6, unsigned seed = 0);

        void build(); //fresh ordered shoe
        void shuffle(); //mix the deque
        void reshuffle(); //discards back in
        Card deal(); //takes from front
        void discardCard(const Card &c);

        bool needsShuffle() const; //25% remaining
        int remaining() const;
        int discardCount() const;

        void configure(int decks);
        int getDecks() const { return numDecks; }
        double decksLeft() const;
};

#endif