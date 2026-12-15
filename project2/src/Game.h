/*
 * File:    Game.h
 * Author:  Joshua Barajas
 * Purpose: table state and round flow
 */

#ifndef GAME_H
#define GAME_H

#include <list>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <vector>
#include "Shoe.h"
#include "Dealer.h"
#include "Player.h"
#include "Strategy.h"
#include "Odds.h"
#include "Sorts.h"
#include "PlayerRecord.h"
#include "AVLTree.h"
#include "Lobby.h"

// one player's result for one round
struct RoundRecord {
    int round;
    std::string player;
    int net;
    std::string result;

    // worst result first, round and name break ties
    bool operator<(const RoundRecord &o) const {
        if (net != o.net) return net < o.net;
        if (round != o.round) return round < o.round;
        return player < o.player;
    }
};

// thrown when input runs out
struct InputEnded {};

class Game {
private:
    Shoe shoe;
    Dealer dealer;
    Strategy strat;
    Lobby lobby;                            // casino floor graph

    std::map<std::string, Player> players;  // name to player
    std::list<std::string> seats;           // seating order
    std::set<std::string> takenNames;       // lower case names
    std::queue<std::string> turnOrder;      // who acts next
    std::list<RoundRecord> history;         // every result
    std::multiset<int> ranksSeen;           // ranks since shuffle

    int roundNum;
    int runningCount;
    int minBet;
    int maxBet;
    int humanSeats;
    int botRounds;
    bool holeCounted;

    // input helpers with validation
    std::string readLine(const std::string &prompt);
    int readInt(const std::string &prompt, int lo, int hi);
    char readChoice(const std::string &prompt, const std::set<char> &valid);
    std::string readName(const std::string &prompt);

    // round steps
    Card draw(bool visible = true);
    void countCard(const Card &c);
    void revealHole();
    void resetCount();
    int botBet(const Player &p) const;
    std::list<std::string> collectBets();
    void dealInitial(const std::list<std::string> &inRound);
    void offerInsurance(const std::list<std::string> &inRound);
    void playerTurn(Player &p);
    char askAction(const Hand &h, bool canDouble, bool canSplit);
    void dealerTurn(const std::list<std::string> &inRound);
    void settle(const std::list<std::string> &inRound);
    void cleanup(const std::list<std::string> &inRound);
    void playRound();

    // display helpers
    void printRules() const;
    void showTable(bool hideHole) const;
    void showStats() const;
    void showHistory() const;
    void showCount() const;
    void showLeaderboard() const;   // AVL tree of players
    void showLosses() const;        // worst rounds, merge sorted
    void showOdds() const;          // dealer bust chance by upcard
    void showFloor() const;         // graph: nearest table and route
    double trueCount() const;
    int seatOf(const std::string &name) const;
    int activeCount() const;
    bool humansActive() const;
public:
    Game(unsigned seed);
    void setup();
    void run();
    void showFinal() const;
};

#endif