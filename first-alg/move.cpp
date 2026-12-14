// includes functions that decide on what move the player should make

#pragma once
#include <iostream>
#include <vector>
#include <thread>
#include "tiles.cpp"

using namespace std;

// move for initial meld?
// function to count sum of tile values?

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

// find valid sets within my board
// find valid moves without refactoring board
// find valid moves WITH refactoring board


// finding potential moves vs. searching (enumerating?) to find the best move 
                                // (^ this should be the part that is parallelized)

void search() {

}


