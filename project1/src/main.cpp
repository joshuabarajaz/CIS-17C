/*
File: main.cpp
Author: Joshua Barajas
Purpose: Project 1, Blackjack
*/

#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cstring> 
#include "Shoe.h"
#include "Card.h"
#include "Hand.h"
//#include "Game.h"
using namespace std;

int main(){
        Hand soft;
    soft.add(Card(1, Suit::Hearts));
    soft.add(Card(6, Suit::Clubs));
    cout << soft.show() << endl;                // [Ah][6c] (17 soft)

    soft.add(Card(9, Suit::Spades));
    cout << soft.show() << endl;                // [Ah][6c][9s] (16)

    Hand bj;
    bj.add(Card(1, Suit::Spades));
    bj.add(Card(13, Suit::Hearts));
    cout << bj.show() << " bj " << bj.isBlackjack() << endl;   // (21 soft) bj 1
    cout << bj.show(true) << endl;              // [As][??]

    Hand pair(20);
    pair.add(Card(8, Suit::Clubs));
    pair.add(Card(8, Suit::Diamonds));
    cout << "split " << pair.canSplit() << ", pair value " << pair.pairValue() << endl;   // split 1, pair value 8

    Hand bust;
    bust.add(Card(10, Suit::Clubs));
    bust.add(Card(12, Suit::Hearts));
    bust.add(Card(5, Suit::Spades));
    cout << bust.show() << " bust " << bust.isBust() << endl;  // (25) bust 1

    return 0;
}

