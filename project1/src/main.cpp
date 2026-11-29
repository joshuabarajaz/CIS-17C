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
#include "Dealer.h"
#include "Player.h"
#include "Strategy.h"
//#include "Game.h"
using namespace std;

int main(){    Dealer d;
    Strategy st;
    Hand h16;  h16.add(Card(10, Suit::Clubs)); h16.add(Card(6, Suit::Hearts));
    Hand s18;  s18.add(Card(1, Suit::Clubs));  s18.add(Card(7, Suit::Hearts));
    Hand p8;   p8.add(Card(8, Suit::Clubs));   p8.add(Card(8, Suit::Hearts));
    Hand h11;  h11.add(Card(6, Suit::Clubs));  h11.add(Card(5, Suit::Hearts));

    cout << "16 vs 10: " << Strategy::actionName(st.advise(h16, 10, true, false)) << endl;  // hit
    cout << "16 vs 6:  " << Strategy::actionName(st.advise(h16, 6, true, false)) << endl;   // stand
    cout << "A7 vs 5:  " << Strategy::actionName(st.advise(s18, 5, true, false)) << endl;   // double down
    cout << "A7 vs 5 no dbl: " << Strategy::actionName(st.advise(s18, 5, false, false)) << endl; // stand
    cout << "8,8 vs 10: " << Strategy::actionName(st.advise(p8, 10, true, true)) << endl;   // split
    cout << "11 vs 6:  " << Strategy::actionName(st.advise(h11, 6, true, false)) << endl;  
}

