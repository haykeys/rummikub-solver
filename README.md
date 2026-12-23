# Rummikub solver

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![std::async + atomic](https://img.shields.io/badge/threads-std%3A%3Aasync%20%2B%20atomic-5C2D91?style=for-the-badge)
![nlohmann/json 3.12](https://img.shields.io/badge/nlohmann%2Fjson-3.12-333333?style=for-the-badge&logo=json&logoColor=white)
![Bash](https://img.shields.io/badge/Bash-run.sh-4EAA25?style=for-the-badge&logo=gnubash&logoColor=white)
![Python devkit](https://img.shields.io/badge/tested%20with-Python%20devkit-3776AB?style=for-the-badge&logo=python&logoColor=white)

A Rummikub player written in C++17. Each turn it searches for the combination of sets that gets rid of the most points from its hand, and it splits that search across threads.

It was built as a final project for a parallel computing course, where players compete on a class leaderboard. The game engine starts the player once per turn, sends the game state as JSON on stdin, and reads the move as JSON from stdout. Each turn has a 1 second limit and 2 cores.

## How a turn works

1. **Read** the turn (hand, board, whether we have already melded, core count) from stdin.
2. **Convert** tile strings like `"7R"` into a 4 × 13 count grid for the hand and into `Tile` lists for the board.
3. **Find candidates:** every run (3–5 tiles) and group (3–4 tiles) that can be made from the hand alone.
4. **Search** for the highest-scoring combination of candidates, in parallel.
5. **Initial meld rule:** if we have not melded yet and the best score is under 30, play nothing.
6. **Extend the board** (after melding): add leftover hand tiles to the ends of runs or to groups already on the table.
7. **Reply** with the complete new board and remaining hand, or `{"draw": true}` if nothing was played.

## Files

| File | What it does |
|---|---|
| `solver/tiles.cpp` | `Tile` and `Tiles` (the count grid), parsing and printing tiles, adding and removing tiles |
| `solver/move.cpp` | candidate generation, DFS search, parallel workers, board extension, the `solver` entry point |
| `solver/player.cpp` | JSON in and out: builds the hand and board, calls `solver`, writes the reply |
| `solver/run.sh` | entry point the engine runs: compiles once per game, then runs the binary |
| `solver/vendor/nlohmann/json.hpp` | [nlohmann/json](https://github.com/nlohmann/json) single-header library (MIT) |

## Build and run

You need a C++17 compiler and bash.

```
cd solver
c++ -std=c++17 -O2 -pthread player.cpp -o /tmp/player
echo '{"game_id":"t","turn":1,"you":"me","you_melded":false,"hand":["8R","9R","10R","11R","1K"],"board":[],"players":[{"id":"me","tiles_left":5}],"rules":{"initial_meld_minimum":30},"limits":{"time_limit_seconds":1.0,"max_cores":2}}' | /tmp/player
```

Expected output:

```
{"board":[["8R","9R","10R","11R"]],"hand":["1K"]}
```

Debug messages go to stderr, never stdout, because the engine reads stdout as the move.

`run.sh` caches the compiled binary in `$TMPDIR` and does not rebuild it if it already exists. When testing changes by hand, compile directly as shown above, or delete the cached file first: `rm -f "$TMPDIR/rummikub-example-cpp"`.

## Testing

The course provides a local devkit (not included in this repo). With it checked out next to `solver/` as `devkit/`:

```
cd devkit
python3 devkit.py turn ../solver < demo-input.json         # one turn
python3 devkit.py selftest ../solver -n 200 --seed 7       # random turns, checks every move is legal
python3 devkit.py play ../solver -g 30 --seed 1589784400   # full games against local bots
```

`selftest` must report `invalid=0`: an illegal move costs the turn and a penalty tile. Using the same `--seed` replays the same cases, which makes before-and-after comparisons fair.

## Algorithm

**Hand representation.** The hand is a 4 × 13 grid of counts (color × number) plus a joker count. Checking for a tile, removing one and copying the whole hand are all constant time, and a copy is only 212 bytes. On random 45-tile hands, the same search ran about 24× faster with the grid than with a plain list of tiles.

**Search.** The search is an exhaustive depth-first search with backtracking over the candidate sets, which finds the exact best combination among sets made from the hand. Each recursive call tries every candidate from index `start` onward that the remaining hand can still make. It recurses with the same index, so a set can be played twice if the hand has two copies of every tile in it. Because candidates are only picked in increasing order, every combination is visited exactly once.

**Board extension.** After melding, `add_to_board` repeatedly tries every hand tile against every board set, until nothing else fits. A tile fits a group if the group has fewer than 4 tiles, the number matches and the color is new. It fits a run if the color matches and the number is one below the lowest or one above the highest. Sets containing a joker are skipped.

## Parallelism

The search tree is split at its first level: candidate *i* is one branch, containing every combination whose first set is *i*. `parallel_solver` starts T workers with `std::async` and gives them one shared `std::atomic<int>` counter. Each worker repeatedly claims the next branch with `fetch_add(1)` and searches it with its own `path` and `best`. `.get()` collects every worker's best, and the highest score wins.

- **Only one shared variable is ever written to:** the counter. The hand and the candidate list are shared but read-only, so no locks are needed. ThreadSanitizer reports no races.
- **Dynamic hand-out matters** because branches are very uneven: early candidates can be followed by many more sets than later ones. On one 22-tile hand, a fixed half-and-half split gave 12,956 vs 583 search calls per thread, while the shared counter gave 6,770 vs 6,769.
- **Correctness check:** on 300 random hands with T = 1, 2 and 8, the parallel search returned the same score as the sequential search every time.

## Versions

Versions are git tags (`git checkout v1` to go back, `git checkout main` to return).

| Tag | What changed | 30 local games vs bots (seed 1589784400) |
|---|---|---|
| `v1` | parallel DFS over sets made from the hand | 0 wins |
| `v2` | also adds leftover hand tiles onto board sets after melding | 6 wins |

With 4 players, about 7–8 wins out of 30 would mean playing evenly with the bots.

## Known limitations

- Jokers are never used in new sets or added to the board, and sets containing jokers are never extended. A joker left in hand costs 30 points.
- Board sets are never rearranged. The player only adds to them.
- The search has no pruning and no internal time limit. Sequential search on random hands averaged about 2 ms at 40 tiles and 36 ms at 45 tiles, but the slowest 45-tile hand took 0.57 s.
- Speedup from adding threads has not been measured yet.

## Roadmap

- Use jokers in new sets and in the initial meld, and add jokers to board sets
- Branch and bound: skip branches whose best possible score cannot beat the current best
- Measure speedup for T = 1, 2, 4, 8 and add a cutoff that stays sequential for small searches
- Rearrange board sets (search over hand + board tiles together)
