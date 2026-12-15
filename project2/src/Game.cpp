/*
 * File:    Game.cpp
 * Author:  Joshua Barajas
 * Purpose: blackjack game loop and rules
 */

#include "Game.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <iterator>
#include <deque>
#include <vector>
#include <cctype>
#include <cstdlib>
#include <stdexcept>
using namespace std;

static string money(int v) {
    return (v < 0 ? "-$" : "+$") + to_string(abs(v));
}

static string lower(string s) {
    transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

Game::Game(unsigned seed)
    : shoe(6, seed), roundNum(0), runningCount(0), minBet(10), maxBet(500),
      humanSeats(0), botRounds(0), holeCounted(false) {
    lobby.buildCasino();
}

string Game::readLine(const string &prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) throw InputEnded();

    size_t a = line.find_first_not_of(" \t\r");
    if (a == string::npos) return "";
    size_t b = line.find_last_not_of(" \t\r");
    return line.substr(a, b - a + 1);
}

int Game::readInt(const string &prompt, int lo, int hi) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t used = 0;
            int v = stoi(s, &used);
            if (used != s.size()) throw invalid_argument("extra text");
            if (v < lo || v > hi) {
                cout << "  please enter a number from " << lo << " to " << hi << ".\n";
                continue;
            }
            return v;
        } catch (const exception &) {
            cout << "  that is not a whole number, try again.\n";
        }
    }
}

char Game::readChoice(const string &prompt, const set<char> &valid) {
    while (true) {
        string s = readLine(prompt);
        if (s.size() == 1) {
            char c = static_cast<char>(tolower(static_cast<unsigned char>(s[0])));
            if (valid.count(c)) return c;
        }
        cout << "  valid options are:";
        for (set<char>::const_iterator it = valid.begin(); it != valid.end(); ++it) {
            cout << ' ' << *it;
        }
        cout << '\n';
    }
}

string Game::readName(const string &prompt) {
    while (true) {
        string n = readLine(prompt);
        if (n.empty()) {
            cout << "  name cannot be blank.\n";
        } else if (n.size() > 12) {
            cout << "  keep names to 12 characters or less.\n";
        } else if (lower(n) == "dealer") {
            cout << "  that name is reserved for the house.\n";
        } else if (takenNames.count(lower(n))) {
            cout << "  that name is already taken.\n";
        } else {
            return n;
        }
    }
}

void Game::printRules() const {
    cout << "\n=============================================\n"
         << "                 BLACKJACK\n"
         << "=============================================\n"
         << " - get closer to 21 than the dealer without going over\n"
         << " - number cards are face value, J Q K are 10, ace is 1 or 11\n"
         << " - an ace plus a ten card on the first two cards is blackjack\n"
         << " - blackjack pays 3:2, other wins pay 1:1, ties push\n"
         << " - dealer stands on all 17s and peeks for blackjack\n"
         << " - double down on any first two cards, one more card only\n"
         << " - split equal value pairs up to 4 hands, double after split ok\n"
         << " - split aces get one card each, 21 after a split is not blackjack\n"
         << " - insurance offered when the dealer shows an ace, pays 2:1\n"
         << " - bets are even dollar amounts from $" << minBet << " to $" << maxBet << '\n'
         << " - type ? during your turn for a basic strategy hint\n"
         << "=============================================\n";
}

void Game::setup() {
    printRules();

    int decks = readInt("\nNumber of decks in the shoe (1-8): ", 1, 8);
    shoe.configure(decks);

    humanSeats = readInt("Human players (0-4): ", 0, 4);
    int minBots = (humanSeats == 0) ? 1 : 0;
    int bots = readInt("Bot players using basic strategy (" + to_string(minBots) + "-4): ", minBots, 4);

    for (int i = 0; i < humanSeats; ++i) {
        string n = readName("Name for player " + to_string(i + 1) + ": ");
        takenNames.insert(lower(n));
        seats.push_back(n);
        players.emplace(n, Player(n, 1000, false));
    }

    for (int i = 0; i < bots; ++i) {
        string n = "Bot-" + to_string(i + 1);
        while (takenNames.count(lower(n))) n += "*";
        takenNames.insert(lower(n));
        seats.push_back(n);
        players.emplace(n, Player(n, 1000, true));
    }

    if (humanSeats == 0) {
        botRounds = readInt("Rounds to simulate (1-500): ", 1, 500);
    }

    cout << "\nPlayers at the table (" << shoe.getDecks() << " deck shoe):\n";
    for (list<string>::const_iterator it = seats.begin(); it != seats.end(); ++it) {
        cout << "  seat " << seatOf(*it) << ": " << players.at(*it).describe() << '\n';
    }
}

void Game::run() {
    while (activeCount() > 0) {
        playRound();

        if (activeCount() == 0) {
            cout << "\nEveryone at the table is out of chips.\n";
            return;
        }

        if (humanSeats > 0 && !humansActive()) {
            cout << "\nAll human players are out of chips.\n";
            return;
        }

        if (humanSeats == 0) {
            if (roundNum >= botRounds) return;
            continue;
        }

        const set<char> menu = {'n', 's', 'h', 'c', 'l', 'o', 'f', 'q'};
        bool next = false;
        while (!next) {
            char c = readChoice("\n[n]ext round, [s]tats, [h]istory, [c]ount, [l]eaderboard, [o]dds, [f]loor, [q]uit: ", menu);
            switch (c) {
                case 'n': next = true; break;
                case 's': showStats(); break;
                case 'h': showHistory(); break;
                case 'c': showCount(); break;
                case 'l': showLeaderboard(); break;
                case 'o': showOdds(); break;
                case 'f': showFloor(); break;
                case 'q': return;
            }
        }
    }
}

void Game::countCard(const Card &c) {
    runningCount += c.hiLo();
    ranksSeen.insert(c.getRank());
}

void Game::resetCount() {
    runningCount = 0;
    ranksSeen.clear();
}

Card Game::draw(bool visible) {
    if (shoe.remaining() == 0) {
        cout << "  (shoe ran out, reshuffling the discards)\n";
        shoe.reshuffle();
        resetCount();
    }
    Card c = shoe.deal();
    if (visible) countCard(c);
    return c;
}

void Game::revealHole() {
    if (!holeCounted) {
        countCard(dealer.getHand().holeCard());
        holeCounted = true;
    }
}

double Game::trueCount() const {
    return runningCount / shoe.decksLeft();
}

void Game::playRound() {
    ++roundNum;
    cout << "\n================ Round " << roundNum << " ================\n";

    if (shoe.needsShuffle()) {
        cout << "  cut card reached, reshuffling the shoe.\n";
        shoe.reshuffle();
        resetCount();
    }

    list<string> inRound = collectBets();
    if (inRound.empty()) {
        cout << "  nobody bet this round.\n";
        return;
    }

    dealInitial(inRound);
    showTable(true);
    offerInsurance(inRound);

    Hand &dh = dealer.getHand();
    if (dealer.upValue() >= 10) {
        if (dh.isBlackjack()) {
            revealHole();
            cout << "\n  Dealer turns over " << dh.holeCard().toString() << " - dealer has BLACKJACK.\n";
            while (!turnOrder.empty()) turnOrder.pop();
            settle(inRound);
            cleanup(inRound);
            return;
        }
        cout << "  dealer checks for blackjack... nothing.\n";
    }

    while (!turnOrder.empty()) {
        string name = turnOrder.front();
        turnOrder.pop();
        playerTurn(players.at(name));
    }

    dealerTurn(inRound);
    settle(inRound);
    cleanup(inRound);
}

int Game::botBet(const Player &p) const {
    int units = 1;
    double tc = trueCount();
    if (tc >= 2) units = static_cast<int>(tc);
    if (units > 8) units = 8;

    int bet = minBet * units;
    int cap = min(maxBet, p.getBankroll());
    if (bet > cap) bet = cap - (cap % 2);
    if (bet < minBet) bet = minBet;
    return bet;
}

list<string> Game::collectBets() {
    list<string> inRound;
    cout << "--- Betting (min $" << minBet << ", max $" << maxBet << ") ---\n";

    for (list<string>::const_iterator it = seats.begin(); it != seats.end(); ++it) {
        Player &p = players.at(*it);
        if (p.isBroke(minBet)) continue;

        int cap = min(maxBet, p.getBankroll());
        int bet = 0;

        if (p.isBot()) {
            bet = botBet(p);
            cout << "  " << p.getName() << " bets $" << bet << '\n';
        } else {
            while (true) {
                bet = readInt("  " + p.getName() + " ($" + to_string(p.getBankroll()) +
                              "), bet " + to_string(minBet) + "-" + to_string(cap) +
                              " or 0 to sit out: ", 0, cap);
                if (bet == 0) break;
                if (bet < minBet) {
                    cout << "  the table minimum is $" << minBet << ".\n";
                } else if (bet % 2 != 0) {
                    cout << "  bets must be even so 3:2 pays whole dollars.\n";
                } else {
                    break;
                }
            }
            if (bet == 0) {
                cout << "  " << p.getName() << " sits out this round.\n";
                continue;
            }
        }

        p.placeBet(bet);
        inRound.push_back(*it);
        turnOrder.push(*it);
    }
    return inRound;
}

void Game::dealInitial(const list<string> &inRound) {
    holeCounted = false;
    for (int pass = 0; pass < 2; ++pass) {
        for (list<string>::const_iterator it = inRound.begin(); it != inRound.end(); ++it) {
            players.at(*it).getHands().front().add(draw());
        }
        dealer.getHand().add(draw(pass == 0));
    }
}

void Game::offerInsurance(const list<string> &inRound) {
    if (!dealer.showsAce()) return;
    cout << "\n  Dealer shows an ace. Insurance costs half your bet and pays 2:1.\n";
    for (list<string>::const_iterator it = inRound.begin(); it != inRound.end(); ++it) {
        Player &p = players.at(*it);
        int cost = p.getHands().front().getBet() / 2;

        if (p.isBot()) {
            cout << "  " << p.getName() << " declines insurance.\n";
        } else if (p.getBankroll() < cost) {
            cout << "  " << p.getName() << " cannot afford insurance.\n";
        } else {
            char c = readChoice("  " + p.getName() + ", buy insurance for $" +
                                to_string(cost) + "? (y/n): ", {'y', 'n'});
            if (c == 'y') {
                p.adjust(-cost);
                p.setInsurance(cost);
            }
        }
    }
}

void Game::playerTurn(Player &p) {
    list<Hand> &hands = p.getHands();
    int idx = 0;

    cout << "\n--- " << p.getName() << "'s turn ---\n";

    for (list<Hand>::iterator it = hands.begin(); it != hands.end(); ++it) {
        ++idx;
        Hand &h = *it;

        if (h.size() == 1) {
            h.add(draw());
            cout << "  hand " << idx << " receives its second card: " << h.show() << '\n';
        }

        if (h.isBlackjack()) {
            cout << "  " << p.getName() << " has BLACKJACK! " << h.show() << '\n';
            h.stand();
            continue;
        }

        if (h.isSplitAces()) {
            cout << "  split aces take one card only: " << h.show() << '\n';
            h.stand();
            continue;
        }

        while (!h.isStood() && !h.isBust() && h.total() < 21) {
            bool canDouble = h.size() == 2 && p.getBankroll() >= h.getBet();
            bool canSplit = h.canSplit() && p.handCount() < 4 && p.getBankroll() >= h.getBet();

            string label = p.getName();
            if (hands.size() > 1) label += " hand " + to_string(idx);
            cout << "  " << label << ": " << h.show() << "  bet $" << h.getBet()
                 << "  vs dealer " << dealer.getHand().upCard().toString() << '\n';

            char act;
            if (p.isBot()) {
                act = strat.advise(h, dealer.upValue(), canDouble, canSplit);
                cout << "  " << p.getName() << " chooses to " << Strategy::actionName(act) << ".\n";
            } else {
                act = askAction(h, canDouble, canSplit);
            }

            switch (act) {
                case 'h': {
                    Card c = draw();
                    h.add(c);
                    cout << "  draws " << c.toString() << " -> " << h.total() << '\n';
                    break;
                }
                case 's':
                    h.stand();
                    break;
                case 'd': {
                    p.adjust(-h.getBet());
                    h.doubleBet();
                    p.getStats().doubles++;
                    Card c = draw();
                    h.add(c);
                    cout << "  doubles to $" << h.getBet() << " and draws "
                         << c.toString() << " -> " << h.total() << '\n';
                    h.stand();
                    break;
                }
                case 'p': {
                    bool aces = h.upCard().isAce();
                    Hand extra(h.getBet(), true);
                    extra.add(h.removeSecond());
                    extra.markSplit(aces);
                    h.markSplit(aces);
                    p.adjust(-h.getBet());
                    p.getStats().splits++;
                    hands.insert(next(it), extra);

                    h.add(draw());
                    cout << "  splits into " << hands.size() << " hands. hand "
                         << idx << " is now " << h.show() << '\n';
                    if (aces) {
                        cout << "  split aces take one card only.\n";
                        h.stand();
                    }
                    break;
                }
            }
        }

        if (h.isBust()) {
            cout << "  BUST with " << h.total() << ".\n";
        } else if (h.total() == 21 && !h.isStood()) {
            cout << "  21! standing automatically.\n";
            h.stand();
        }
    }
}

char Game::askAction(const Hand &h, bool canDouble, bool canSplit) {
    set<char> valid = {'h', 's', '?'};
    string prompt = "  [h]it, [s]tand";
    if (canDouble) {
        valid.insert('d');
        prompt += ", [d]ouble";
    }
    if (canSplit) {
        valid.insert('p');
        prompt += ", s[p]lit";
    }
    prompt += ", [?] hint: ";

    while (true) {
        char c = readChoice(prompt, valid);
        if (c != '?') return c;
        char tip = strat.advise(h, dealer.upValue(), canDouble, canSplit);
        cout << "  basic strategy says: " << Strategy::actionName(tip) << '\n';
    }
}

void Game::dealerTurn(const list<string> &inRound) {
    Hand &dh = dealer.getHand();
    revealHole();
    cout << "\n--- Dealer's turn ---\n";
    cout << "  dealer turns over " << dh.holeCard().toString() << ": " << dh.show() << '\n';

    bool anyLive = false;
    for (list<string>::const_iterator it = inRound.begin(); it != inRound.end() && !anyLive; ++it) {
        const list<Hand> &hs = players.at(*it).getHands();
        anyLive = find_if(hs.begin(), hs.end(), [](const Hand &h) {
            return !h.isBust() && !h.isBlackjack();
        }) != hs.end();
    }
    if (!anyLive) {
        cout << "  no live hands left, dealer does not draw.\n";
        return;
    }

    while (dealer.shouldHit()) {
        Card c = draw();
        dh.add(c);
        cout << "  dealer draws " << c.toString() << " -> " << dh.total() << '\n';
    }

    if (dh.isBust()) cout << "  Dealer BUSTS with " << dh.total() << "!\n";
    else cout << "  dealer stands on " << dh.total() << ".\n";
}

void Game::settle(const list<string> &inRound) {
    const Hand &dh = dealer.getHand();
    bool dealerBJ = dh.isBlackjack();
    int dTotal = dh.total();

    cout << "\n--- Results (dealer " << dh.show() << ") ---\n";

    for (list<string>::const_iterator nit = inRound.begin(); nit != inRound.end(); ++nit) {
        Player &p = players.at(*nit);
        PlayerStats &st = p.getStats();
        int wagered = p.getInsurance();
        int returned = 0;
        string summary;

        if (p.getInsurance() > 0) {
            if (dealerBJ) {
                returned += p.getInsurance() * 3;
                cout << "  " << p.getName() << " insurance wins " << money(p.getInsurance() * 2) << '\n';
            } else {
                cout << "  " << p.getName() << " loses the $" << p.getInsurance() << " insurance bet.\n";
            }
        }

        const list<Hand> &hs = p.getHands();
        for (list<Hand>::const_iterator it = hs.begin(); it != hs.end(); ++it) {
            const Hand &h = *it;
            int pay = 0;
            string outcome;
            wagered += h.getBet();
            st.handsPlayed++;

            if (h.isBust()) {
                outcome = "bust";
                st.busts++;
                st.losses++;
            } else if (dealerBJ) {
                if (h.isBlackjack()) {
                    outcome = "push";
                    pay = h.getBet();
                    st.pushes++;
                } else {
                    outcome = "lose";
                    st.losses++;
                }
            } else if (h.isBlackjack()) {
                outcome = "blackjack";
                pay = h.getBet() + h.getBet() * 3 / 2;
                st.blackjacks++;
                st.wins++;
            } else if (dh.isBust() || h.total() > dTotal) {
                outcome = "win";
                pay = h.getBet() * 2;
                st.wins++;
            } else if (h.total() == dTotal) {
                outcome = "push";
                pay = h.getBet();
                st.pushes++;
            } else {
                outcome = "lose";
                st.losses++;
            }

            returned += pay;
            if (!summary.empty()) summary += ", ";
            summary += outcome;
            cout << "  " << left << setw(10) << p.getName() << right << h.show()
                 << "  $" << h.getBet() << " -> " << outcome << '\n';
        }

        p.adjust(returned);
        p.setInsurance(0);
        int net = returned - wagered;
        cout << "  " << left << setw(10) << p.getName() << right << "net " << money(net)
             << ", bankroll $" << p.getBankroll() << "\n";
        history.push_back(RoundRecord{roundNum, *nit, net, summary});
    }
}

void Game::cleanup(const list<string> &inRound) {
    revealHole();

    for (list<string>::const_iterator nit = inRound.begin(); nit != inRound.end(); ++nit) {
        Player &p = players.at(*nit);
        list<Hand> &hs = p.getHands();
        for (list<Hand>::iterator it = hs.begin(); it != hs.end(); ++it) {
            list<Card> used = it->takeCards();
            for_each(used.begin(), used.end(), [this](const Card &c) { shoe.discardCard(c); });
        }
        p.clearHands();
        if (p.isBroke(minBet)) {
            cout << "  " << p.getName() << " is out of chips and leaves the table.\n";
        }
    }

    list<Card> used = dealer.getHand().takeCards();
    for_each(used.begin(), used.end(), [this](const Card &c) { shoe.discardCard(c); });
    dealer.reset();
}

int Game::seatOf(const string &name) const {
    list<string>::const_iterator it = find(seats.begin(), seats.end(), name);
    if (it == seats.end()) return -1;
    return static_cast<int>(distance(seats.begin(), it)) + 1;
}

int Game::activeCount() const {
    int n = 0;
    for (map<string, Player>::const_iterator it = players.begin(); it != players.end(); ++it) {
        if (!it->second.isBroke(minBet)) ++n;
    }
    return n;
}

bool Game::humansActive() const {
    for (map<string, Player>::const_iterator it = players.begin(); it != players.end(); ++it) {
        if (!it->second.isBot() && !it->second.isBroke(minBet)) return true;
    }
    return false;
}

void Game::showTable(bool hideHole) const {
    cout << "\n  " << dealer.describe() << ": " << dealer.getHand().show(hideHole) << '\n';
    for (list<string>::const_iterator it = seats.begin(); it != seats.end(); ++it) {
        const Player &p = players.at(*it);
        const list<Hand> &hs = p.getHands();
        for (list<Hand>::const_iterator h = hs.begin(); h != hs.end(); ++h) {
            cout << "  seat " << seatOf(*it) << " " << left << setw(10) << p.getName()
                 << right << h->show() << "  bet $" << h->getBet() << '\n';
        }
    }
}

void Game::showStats() const {
    cout << "\n--- Player stats ---\n";
    cout << left << setw(11) << "name" << right << setw(7) << "bank" << setw(7) << "net"
         << setw(6) << "hands" << setw(5) << "W" << setw(5) << "L" << setw(5) << "P"
         << setw(5) << "BJ" << setw(6) << "bust" << setw(6) << "dbl" << setw(6) << "spl"
         << setw(7) << "win%" << '\n';

    for (map<string, Player>::const_iterator it = players.begin(); it != players.end(); ++it) {
        const Player &p = it->second;
        const PlayerStats &s = p.getStats();
        double pct = s.handsPlayed ? 100.0 * s.wins / s.handsPlayed : 0.0;
        cout << left << setw(11) << p.getName() << right << setw(7) << p.getBankroll()
             << setw(7) << p.net() << setw(6) << s.handsPlayed << setw(5) << s.wins
             << setw(5) << s.losses << setw(5) << s.pushes << setw(5) << s.blackjacks
             << setw(6) << s.busts << setw(6) << s.doubles << setw(6) << s.splits
             << setw(6) << fixed << setprecision(1) << pct << "%\n";
    }
}

void Game::showHistory() const {
    cout << "\n--- Last 10 results, newest first ---\n";
    if (history.empty()) {
        cout << "  no rounds played yet.\n";
        return;
    }
    int shown = 0;
    for (list<RoundRecord>::const_reverse_iterator it = history.rbegin();
         it != history.rend() && shown < 10; ++it, ++shown) {
        cout << "  round " << setw(3) << it->round << "  " << left << setw(10) << it->player
             << right << setw(7) << money(it->net) << "  " << it->result << '\n';
    }
}

void Game::showCount() const {
    cout << "\n--- Card count (hi-lo) ---\n";
    cout << "  running count " << runningCount << ", true count " << fixed << setprecision(1)
         << trueCount() << '\n';
    cout << "  cards left " << shoe.remaining() << ", in discard " << shoe.discardCount()
         << ", seen since shuffle " << ranksSeen.size() << '\n';
    cout << "  seen by rank:";
    for (int r = 1; r <= 13; ++r) {
        cout << ' ' << Card(r).rankStr() << '=' << ranksSeen.count(r);
    }
    cout << '\n';
}

void Game::showLeaderboard() const {
    vector<PlayerRecord> recs;
    for (map<string, Player>::const_iterator it = players.begin(); it != players.end(); ++it) {
        recs.push_back(PlayerRecord(it->first, it->second.net(), it->second.getStats().handsPlayed));
    }

    // sort two ways and check they agree
    vector<PlayerRecord> viaQuick(recs);
    mergeSort(recs);
    quickSort(viaQuick);
    bool agree = (recs.size() == viaQuick.size());
    for (size_t i = 0; agree && i < recs.size(); ++i) {
        if (!(recs[i] == viaQuick[i])) agree = false;
    }

    // inserting in sorted order is the worst case for a plain BST
    AVLTree<PlayerRecord> tree;
    for (size_t i = 0; i < recs.size(); ++i) tree.insert(recs[i]);

    vector<PlayerRecord> ordered;
    tree.collect(ordered);      // smallest net first

    cout << "\n--- Leaderboard (AVL tree) ---\n";
    int place = 1;
    for (vector<PlayerRecord>::const_reverse_iterator it = ordered.rbegin();
         it != ordered.rend(); ++it) {
        cout << "  " << place++ << ". " << left << setw(10) << it->name << right
             << setw(7) << money(it->net) << "  " << it->hands << " hands\n";
    }
    cout << "  tree: " << tree.size() << " nodes, height " << tree.height() << ", "
         << tree.rotationCount() << " rotations, valid " << (tree.isValid() ? "yes" : "no") << '\n';
    cout << "  merge sort and quicksort agree: " << (agree ? "yes" : "no") << '\n';
}

void Game::showLosses() const {
    if (history.empty()) return;

    vector<RoundRecord> all(history.begin(), history.end());
    mergeSort(all);             // worst result first

    cout << "\n  biggest losses of the session:\n";
    int n = 0;
    for (vector<RoundRecord>::const_iterator it = all.begin(); it != all.end() && n < 3; ++it, ++n) {
        if (it->net >= 0) break;
        cout << "    round " << setw(3) << it->round << "  " << left << setw(10) << it->player
             << right << money(it->net) << "  (" << it->result << ")\n";
    }
    if (n == 0 || all.front().net >= 0) cout << "    none\n";
}

void Game::showOdds() const {
    // cards still unseen, by blackjack value (10 covers T J Q K)
    int decks = shoe.getDecks();
    int left[11] = {0};
    for (int v = 1; v <= 9; ++v) {
        left[v] = 4 * decks - static_cast<int>(ranksSeen.count(v));
    }
    left[10] = 16 * decks - static_cast<int>(ranksSeen.count(10) + ranksSeen.count(11)
             + ranksSeen.count(12) + ranksSeen.count(13));
    int cards = 0;
    for (int v = 1; v <= 10; ++v) cards += left[v];

    cout << "\n--- Dealer bust chance by upcard ---\n";
    cout << "  (from the " << cards << " cards not seen since the shuffle)\n";
    for (int up = 2; up <= 11; ++up) {
        int v = (up == 11) ? 1 : up;
        if (left[v] == 0) continue;

        int work[11];
        for (int i = 0; i <= 10; ++i) work[i] = left[i];
        work[v]--;              // the upcard is out of the shoe
        double chance = (up == 11) ? dealerBustChance(11, true, work, cards - 1)
                                   : dealerBustChance(up, false, work, cards - 1);
        cout << "  dealer shows " << setw(2) << (up == 11 ? string("A") : to_string(up))
             << "  busts " << fixed << setprecision(1) << chance * 100 << "%\n";
    }
}

void Game::showFloor() const {
    cout << "\n--- Casino floor ---\n";
    lobby.print();

    int start = 0;      // the entrance
    int target = lobby.nearestOpen(start);
    if (target < 0) {
        cout << "  no open tables right now.\n";
        return;
    }
    cout << "  nearest open table from " << lobby.nameOf(start) << ": "
         << lobby.nameOf(target) << '\n';

    vector<int> path;
    int dist = lobby.shortestRoute(start, target, path);
    cout << "  shortest walk (" << dist << " steps):";
    for (size_t i = 0; i < path.size(); ++i) {
        cout << (i ? " ->" : "") << ' ' << lobby.nameOf(path[i]);
    }
    cout << '\n';
}

void Game::showFinal() const {
    cout << "\n================ Final standings ================\n";
    cout << "  rounds played: " << roundNum << '\n';

    priority_queue<pair<int, string> > ranking;
    for (map<string, Player>::const_iterator it = players.begin(); it != players.end(); ++it) {
        ranking.push(make_pair(it->second.getBankroll(), it->first));
    }
    int place = 1;
    while (!ranking.empty()) {
        pair<int, string> top = ranking.top();
        ranking.pop();
        const Player &p = players.at(top.second);
        cout << "  " << place++ << ". " << left << setw(10) << top.second << right
             << " $" << setw(5) << top.first << "  (" << money(p.net()) << ", peak $"
             << p.getStats().peak << ")\n";
    }

    if (history.empty()) return;

    multimap<string, int> byPlayer;
    for (list<RoundRecord>::const_iterator it = history.begin(); it != history.end(); ++it) {
        byPlayer.insert(make_pair(it->player, it->net));
    }
    cout << "\n  best and worst single round per player:\n";
    for (multimap<string, int>::const_iterator it = byPlayer.begin(); it != byPlayer.end();
         it = byPlayer.upper_bound(it->first)) {
        pair<multimap<string, int>::const_iterator, multimap<string, int>::const_iterator> range =
            byPlayer.equal_range(it->first);
        int best = range.first->second;
        int worst = range.first->second;
        for (multimap<string, int>::const_iterator r = range.first; r != range.second; ++r) {
            best = max(best, r->second);
            worst = min(worst, r->second);
        }
        cout << "    " << left << setw(10) << it->first << right << " best " << setw(6)
             << money(best) << "  worst " << setw(6) << money(worst) << '\n';
    }

    deque<RoundRecord> top(history.begin(), history.end());
    sort(top.begin(), top.end(), [](const RoundRecord &a, const RoundRecord &b) {
        return a.net > b.net;
    });
    cout << "\n  biggest wins of the session:\n";
    int n = 0;
    for (deque<RoundRecord>::const_iterator it = top.begin(); it != top.end() && n < 3; ++it, ++n) {
        if (it->net <= 0) break;
        cout << "    round " << setw(3) << it->round << "  " << left << setw(10) << it->player
             << right << money(it->net) << "  (" << it->result << ")\n";
    }
    if (n == 0) cout << "    none\n";

    showLosses();
    showLeaderboard();
    showFloor();
}