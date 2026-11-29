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

           for (int i = 0; i < 5; ++i) {
        Card c = shoe.deal();
        cout << "dealt " << c.toString()
             << "  value " << c.value()
             << "  up " << c.upValue()
             << "  hilo " << c.hiLo() << endl;
        shoe.discardCard(c);
    }
        cout << "remaining: " << shoe.remaining() << endl;
    cout << "discarded: " << shoe.discardCount() << endl;

    shoe.reshuffle();
    cout << "after reshuffle: " << shoe.remaining() << endl;

    Card a(1, Suit::Hearts), b(1, Suit::Spades), k(13, Suit::Hearts);
    cout << "Ah == Ah: " << (a == a) << endl;   // expect 1
    cout << "Ah == As: " << (a == b) << endl;   // expect 0
    cout << "Ah <  As: " << (a < b) << endl;    // expect 1
    cout << "Kh <  Ah: " << (k < a) << endl;    // expect 0

    cout << a.toString() << " value " << a.value() << " up " << a.upValue()
    << " hilo " << a.hiLo() << endl;   // expect [Ah] value 1 up 11 hilo -1
    
    return 0;
}

