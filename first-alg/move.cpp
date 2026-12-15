// includes functions that decide on what move the player should make

#pragma once
#include <iostream>
#include <vector>
#include <thread>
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

    }

    

}

Result worker(const Tiles& hand, const vector<vector<Tile>>& cands, int start, vector<int>& path, int score, Result& best) {

}

// parallel solve

void solve(const Tiles& hand, melded, t) {

}
