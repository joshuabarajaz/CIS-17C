/*
 * File:    Odds.cpp
 * Author:  Joshua Barajas
 * Purpose: recursive hand math
 */

#include "Odds.h"

int bestTotal(const std::vector<int> &vals, int i, int sum) {
    // no cards left, so the sum is the answer
    if (i == static_cast<int>(vals.size())) return sum;

    // an ace can be 1 or 11, so try both
    if (vals[i] == 1) {
        int low = bestTotal(vals, i + 1, sum + 1);
        int high = bestTotal(vals, i + 1, sum + 11);
        return (high <= 21) ? high : low;
    }

    // any other card just adds its value
    return bestTotal(vals, i + 1, sum + vals[i]);
}

double dealerBustChance(int total, bool soft, int left[11], int cardsLeft) {
    if (total > 21) return 1.0;     // busted
    if (total >= 17) return 0.0;    // dealer stands
    if (cardsLeft <= 0) return 0.0; // empty shoe, nothing to draw

    double chance = 0.0;
    for (int v = 1; v <= 10; ++v) {
        if (left[v] == 0) continue;

        // chance of drawing this value
        double p = static_cast<double>(left[v]) / cardsLeft;

        // work out the new total
        int newTotal;
        bool newSoft = soft;
        if (v == 1) {
            // ace is 11 if it fits, else 1
            if (total + 11 <= 21) {
                newTotal = total + 11;
                newSoft = true;
            } else {
                newTotal = total + 1;
            }
        } else {
            newTotal = total + v;
            // a soft hand that busts turns its ace into a 1
            if (newTotal > 21 && soft) {
                newTotal -= 10;
                newSoft = false;
            }
        }

        left[v]--;      // take the card out
        chance += p * dealerBustChance(newTotal, newSoft, left, cardsLeft - 1);
        left[v]++;      // put it back
    }
    return chance;
}