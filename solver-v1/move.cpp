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

                // is every cell in the window >= 1?
                bool valid = true;
                for (int col = start; col <= end; col++) {
                    if (tiles.grid[row][col] == 0) valid = false;
                }

                // build the set (one tile per cell) and add it to the list
                if (valid) {
                    vector<Tile> s;
                    for (int col = start; col <= end; col++) {
                        Tile t = {Color(row), col + 1, false};
                        s.push_back(t);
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
            bool valid = true;
            for (Color c : combo) {
                if (tiles.grid[c][i] == 0) valid = false;
            }

            if (valid) {
                vector<Tile> s;
                for (Color c : combo) {
                    Tile t = {Color(c), i + 1, false};
                    s.push_back(t);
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
    for (const Tile& t : s) {
        if (hand.grid[t.color][t.number - 1] == 0) return false;
    }
    return true;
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
