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


}