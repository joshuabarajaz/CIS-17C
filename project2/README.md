# Project 2: Blackjack, Advanced Data Structures

Joshua Barajas

Extends the Project 1 console Blackjack in C++ with a hash table,
recursion, recursive sorts, an AVL tree, and a graph.

## Build and run

```
make
./blackjack
./blackjack 7
```

`./blackjack 7` uses a fixed seed, so the same shuffle repeats.
`make clean` removes the executable.

## Verify

```
g++ -std=c++17 -Wall -Wextra -Isrc tests/verify.cpp src/Card.cpp src/Hand.cpp src/Strategy.cpp src/Odds.cpp src/Lobby.cpp -o verify
./verify
```

It should end with "All checks passed."

## What was added

| Topic | Where | Used for |
|---|---|---|
| Hash table (chaining) | `HashTable.h`, `Strategy.cpp` | Basic strategy lookups |
| Recursion | `Odds.cpp`, `Hand.cpp` | Hand total with aces, dealer bust chance |
| Recursive sorts | `Sorts.h` | Merge sort and quicksort on round results |
| AVL tree | `AVLTree.h`, `PlayerRecord.h` | Leaderboard that stays balanced |
| Graph | `Lobby.h`, `Lobby.cpp` | Casino floor map, BFS and Dijkstra |

## New menu keys

Between rounds: `[l]` leaderboard, `[o]` dealer bust odds, `[f]` casino floor.

## Files

| Folder | Contents |
|---|---|
| `src/` | Source code |
| `tests/` | `verify.cpp` and `make_outputs.sh` |
| `docs/` | Project report (PDF) and screenshots |
| `Makefile` | Build instructions |

Full details are in `docs/Barajas_Joshua_Project2_Report.pdf`.