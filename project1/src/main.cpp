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
//#include "Game.h"
using namespace std;

int main(){
    unsigned seed = static_cast<unsigned>(time(nullptr));

    Shoe shoe(1, seed); //1 deck
    cout << "remaining: " << shoe.remaining() << endl;

        // deal 5, print, then discard
    for (int i = 0; i < 5; ++i) {
        Card c = shoe.deal();
        cout << "dealt rank " << c.getRank() << endl;
        shoe.discardCard(c);
    }
    cout << "remaining: " << shoe.remaining() << endl;     // expect 47
    cout << "discarded: " << shoe.discardCount() << endl;           // expect 5

        shoe.reshuffle();
    cout << "after reshuffle: " << shoe.remaining() << endl;   // expect 52

            cout << "dealt " << c.toString()
             << "  value " << c.value()
             << "  up " << c.upValue()
             << "  hilo " << c.hiLo() << endl;


}