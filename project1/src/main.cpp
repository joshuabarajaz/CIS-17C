/*
 * File:    main.cpp
 * Author:  Joshua Barajas
 * Purpose: Project 1
 */

#include <iostream>
#include <ctime>
#include "Game.h"
using namespace std;

int main() {
    unsigned seed = static_cast<unsigned>(time(nullptr));
    Game game(seed);

    try {
        game.setup();
        game.run();
    } catch (const InputEnded &) {
        cout << "\n\n(input ended)\n";
    }

    game.showFinal();
    cout << "\nThanks for playing!\n";
    return 0;
}