# Project 1: Blackjack

Joshua Barajas

Console Blackjack in C++ for 1 to 4 human players and up to 4 bots.
Bots use basic strategy and Hi-Lo card counting. Built with STL
containers only, no `std::vector`.

## Build and run

```
make
./blackjack
```

`make clean` removes the executable.

## Features

- 1 to 8 deck shoe, reshuffles at the cut card
- Hit, stand, double down, split (up to 4 hands), insurance
- Blackjack pays 3:2, dealer stands on all 17s
- `?` during your turn shows the basic strategy move
- Between rounds: stats, history, and card count

## Files

| Folder | Contents |
|---|---|
| `src/` | Source code (Card, Shoe, Hand, Participant, Player, Dealer, Strategy, Game, main) |
| `docs/` | Project report (PDF and LaTeX) and screenshots |
| `Makefile` | Build instructions |

## STL used

map, multimap, set, multiset, list, stack, queue, priority_queue, deque,
iterators (const, reverse), and the algorithms shuffle, sort, find,
find_if, for_each, accumulate, count_if.

Full details are in `docs/Project1_Report.pdf`.