/*
 * File:    Strategy.h
 * Author:  Joshua Barajas
 * Purpose: basic strategy lookup tables
 */

#ifndef STRATEGY_H
#define STRATEGY_H

#include <map>
#include <string>
#include <utility>
#include "Hand.h"

/*
 * table codes:
 *   H hit, S stand, P split
 *   D double, otherwise hit
 *   X double, otherwise stand
 * key is (player total, dealer upcard 2..11)
 */
class Strategy {
private:
    typedef std::map<std::pair<int, int>, char> Table;
    Table hard;
    Table soft;
    Table pairs;

    void fillRow(Table &t, int total, const std::string &row);
public:
    Strategy();

    // returns lower case h, s, d, or p
    char advise(const Hand &h, int dealerUp, bool canDouble, bool canSplit) const;
    static std::string actionName(char a);
};

#endif