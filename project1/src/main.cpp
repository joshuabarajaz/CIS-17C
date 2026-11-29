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
//#include "Game.h"
using namespace std;

int main(){    Dealer d;
        Player p("Josh", 1000, false);
    cout << p.describe() << endl;// Josh (human) $1000
    p.placeBet(20);
    cout << "after bet: $" << p.getBankroll() << ", hands " << p.handCount() << endl;   // $980, 1
    p.adjust(40);                                     // win pays 2x
    cout << "after win: $" << p.getBankroll() << ", net " << p.net() << endl;          // $1020, net 20
    cout << "bad bet ok? " << p.placeBet(5000) << endl;                                 // 0

    Player b("Bot-1", 1000, true);
    cout << b.describe() << endl;                     // Bot-1 (bot) $1000
}

