/*
 * File:    main.cpp
 * Author:  Joshua Barajas
 * Purpose: Project 1
 */

 #include <cstdlib>
#include <iostream>
#include <ctime>
#include "Game.h"
using namespace std;

int main(int argc, char *argv[]) {
    unsigned seed = static_cast<unsigned>(time(nullptr));
    if (argc > 1) seed = static_cast<unsigned>(atoi(argv[1]));   // fixed seed for testing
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