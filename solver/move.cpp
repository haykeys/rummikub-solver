// includes functions that decide on what move the player should make

#pragma once
#include <iostream>
#include <vector>
#include <thread>
#include <atomic>
#include <future>
#include <functional>
#include "tiles.cpp"

using namespace std;

struct Result {
    int score = 0;
    vector<int> sets;
 };


// Compute sum of face values
int sum_values(const vector<Tile>& s) {
    int sum = 0;
    for (const Tile& t : s) {
        sum += t.number;
        if (t.is_joker) {
            sum += 30;
        }
    }
    return sum;
}

// Run: same color, consecutive numbers
// may not exceed 13 tiles
// may not repeat a number
void find_runs(const Tiles& tiles, vector<vector<Tile>>& out) {
    for (int row = 0; row < 4; row++) { // color row
        for (int start = 0; start < 13; start++) {
            for (int k = 3; k <= 5; k++) { // run length

                int end = start + k - 1;
                if (end > 12) break;

                // empty cells in window
                int missing = 0;
                for (int col = start; col <= end; col++) {
                    if (tiles.grid[row][col] == 0) {
                        missing++;
                    }
                }

                // build the set: no gaps, or exactly one gap filled by a joker
                if (missing == 0 || (missing == 1 && tiles.jokers >= 1)) {
                    vector<Tile> s;
                    for (int col = start; col <= end; col++) {
                        if (tiles.grid[row][col] == 0) {
                            Tile j = {R, 0, true}; // joker fills the gap
                            s.push_back(j);
                        } else {
                            Tile t = {Color(row), col + 1, false};
                            s.push_back(t);
                        }
                    }

                    out.push_back(s);
                }

            }
        }
    }

}

// Group: Same number all in different colors
// at most 4 tiles
vector<vector<Color>> group_combos = {
    {R, B, Y}, {B, Y, K}, {R, Y, K}, {R, B, K}, {R, B, Y, K}
};

void find_groups(const Tiles& tiles, vector<vector<Tile>>& out) {
    for (int i = 0; i < 13; i++) {
        for (const auto& combo : group_combos) {
            // how many colors in this combo are missing?
            int missing = 0;
            for (Color c : combo) {
                if (tiles.grid[c][i] == 0) missing++;
            }

            // build the set: no gaps, or exactly one color filled by a joker
            if (missing == 0 || (missing == 1 && tiles.jokers >= 1)) {
                vector<Tile> s;
                for (Color c : combo) {
                    if (tiles.grid[c][i] == 0) {
                        Tile j = {R, 0, true}; // joker fills the missing color
                        s.push_back(j);
                    } else {
                        Tile t = {Color(c), i + 1, false};
                        s.push_back(t);
                    }
                }
                out.push_back(s);
            }
        }
    }

}

vector<vector<Tile>> find_candidates(const Tiles& tiles) {
    vector<vector<Tile>> candidates;
    find_runs(tiles, candidates);
    find_groups(tiles, candidates);
    return candidates;
}

// -------------------------------------------------

// can i make these candidate sets with whatever tiles in my hand?
bool can_make(const Tiles& hand, const vector<Tile>& s) {
    int req = 0;
    for (const Tile& t : s) {
        if (t.is_joker) {
            req++;
            continue;
        }
        if (hand.grid[t.color][t.number - 1] == 0) return false;
    }
    return req <= hand.jokers;
}

// can i add this tile to this set?
bool can_add(const vector<Tile>& s, const Tile& t) {
    if (t.is_joker) return false;
    for (const Tile& x : s) {
        if (x.is_joker) return false;
    }

    // group or run?
    bool group = (s[0].number == s[1].number);

    if (group) {
        if (s.size() >= 4) return false;
        for (const Tile& x : s) {
            if (x.color == t.color) return false;
            if (x.number != t.number) return false;
        }
        return true;
    }

    // if run
    if (s.size() >= 13) return false;
    for (const Tile& x : s) {
        if (x.color != t.color) return false;
    }

    int l = 13, h = 1;
    for (const Tile& x : s) {
        l = min(l, x.number);
        h = max(h, x.number);
    }
    bool add_to_front = (t.number == l - 1);
    bool add_to_back = (t.number == h + 1);
    
    return add_to_front || add_to_back;
}

// add hand tiles onto existing board sets; only after melding
// returns how many tiles were added, so player.cpp knows whether we played anything
int add_to_board(vector<vector<Tile>>& board, Tiles& hand) {
    int added = 0;
    bool changed = true;

    // repeat until nothing fits: adding 9R to 6R 7R 8R can make 10R fit next
    while (changed) {
        changed = false;

        for (auto& s : board) {
            for (int row = 0; row < 4; row++) {
                for (int col = 0; col < 13; col++) {  
                    if (hand.grid[row][col] == 0) continue;   

                    Tile t = {Color(row), col + 1, false};
                    if (can_add(s, t)) {
                        s.push_back(t);
                        remove_tile(hand, t); 
                        added++;
                        changed = true;
                    }
                }
            }
        }
    }
    return added;
}


// finding potential moves (above) vs. searching (enumerating?) to find the best move 
                                // (^ this should be the part that is parallelized)

// recursively search using DFS ... treat as tree
void search(const Tiles& hand, const vector<vector<Tile>>& cands, int start, 
            vector<int>& path, int score, Result& best) {

    if (score > best.score) {
        best.score = score;
        best.sets = path;
    }

    for (int i = start; i < (int)cands.size(); i++) {
        if (!can_make(hand, cands[i])) continue;

        Tiles next = hand;
        for (const Tile& t : cands[i]) {
            remove_tile(next, t);
        }
        
        path.push_back(i);
        search(next, cands, i, path, score + sum_values(cands[i]), best);
        path.pop_back();
    }
}

// what each thread does
// take a ticket from next (atomic) -> search that branch
Result worker(const Tiles& hand, const vector<vector<Tile>>& cands, atomic<int>& ticket) {
    vector<int> path;
    Result best;

    while (true) {
        int i = ticket.fetch_add(1);
        if (i >= (int)cands.size()) break;
        if (!can_make(hand, cands[i])) continue;
    
        Tiles next = hand;
        for (const Tile& t : cands[i]) {
            remove_tile(next, t);
        }
        path.push_back(i);
        search(next, cands, i, path, sum_values(cands[i]), best);
        path.pop_back();
    }
    return best;
}


// parallel solver: which combination of tiles would score the highest for each turn?
Result parallel_solver(const Tiles& hand, const vector<vector<Tile>>& cands, int T) {
    atomic<int> ticket(0);

    vector<future<Result>> futures;
    for (int k = 0; k < T; k++) {
        futures.push_back(async(launch::async, worker, cref(hand), cref(cands), ref(ticket)));
    }

    Result best;
    for (auto& f : futures) {
        Result r = f.get();
        if (r.score > best.score) best = r;
    }
    return best;
}


// make candidates -> checks melded (t/f) -> returns sets i can make 
// call parallel_solver
// hand, melded = true if initial meld done and else false, T = number of threads (limits given in json)
vector<vector<Tile>> solver(const Tiles& hand, bool melded, int T) {
    vector<vector<Tile>> cands = find_candidates(hand);

    vector<int> path;
    Result best = parallel_solver(hand, cands, T);

    if (melded == false && best.score < 30) return {};

    vector<vector<Tile>> answer;
    for (int i : best.sets) {
        answer.push_back(cands[i]);
    }
    return answer;
}
