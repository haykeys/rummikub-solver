// includes functions that have to do with tiles + sets of tiles such as board/hand

#include <iostream>
#include <string>
#include <vector>
#include "vendor/nlohmann/json.hpp"

using json = nlohmann::json;
using namespace std;

// -------------------------------------------------

enum Color {
    R = 0,
    B = 1,
    Y = 2,
    K = 3
};

// for one tile
struct Tile {
    Color color;
    int number;
    bool is_joker;
};

// for board & hand
struct Tiles {
    int grid[4][13] = {}; // represented as grid; containing number of each tile
    int jokers = 0; // count jokers
};

// -------------------------------------------------

// parse tile, string to tile (as represented in game, bc this 2d array
// representation is so that we can look at our tiles more efficiently)

bool parse_tile(const string s, Tile& out) {
    if (s == "JOKER") { // for jokers, set color & number to random value
        out.is_joker = true;
        out.color = R; 
        out.number = 0;
        return true;
    }

    if (s.size() < 2 || s.size() > 3) { // invalid input
        return false;
    }

    // Assign to color
    Color color;
    switch (s.back()) {
        case 'R': 
            color = R; break;
        case 'B': 
            color = B; break;
        case 'Y': 
            color = Y; break;
        case 'K': 
            color = K; break;
        default: return false;
    }

    // Number
    string s_number = s.substr(0, s.size()-1);
    int number = stoi(s_number); // convert string to integer

    if (number < 1 || number > 13) {
        return false;
    }

    out.color = color;
    out.number = number;
    out.is_joker = false;
    return true;
}

// -------------------------------------------------

void add_tile(Tiles& tiles, const Tile& t) {
    if (t.is_joker) {
        tiles.jokers++;
    } else {
        tiles.grid[t.color][t.number-1]++;
    }
}

bool remove_tile(Tiles& tiles, const Tile& t) {
    if (t.is_joker) {
        if (tiles.jokers <= 0) {
            return false;
        }
        tiles.jokers--;

    } else {
        if (tiles.grid[t.color][t.number-1] <= 0) {
            return false;
        }
        tiles.grid[t.color][t.number-1]--;
    }
    return true;
}

// -------------------------------------------------

// print tiles (?)

// tile (like one tile) to string & tiles (whole board/hand) to string

string tile_to_string(const Tile& t) {
    if (t.is_joker) return "JOKER";

    string str_tile = to_string(t.number);

    switch (t.color) {
        case R:
            str_tile.append("R"); break;
        case B:
            str_tile.append("B"); break;
        case Y:
            str_tile.append("Y"); break;
        case K:
            str_tile.append("K"); break;
        default: break;
    }
    return str_tile;
}

vector<string> tiles_to_string(const Tiles& tiles) {
    vector<string> gridstr;

    // loop through grid
        // if 0 -> move on
        // if 1 -> push back 1 (call tile to string once + append to vector)
        // if 2 -> push back 2 of the same tile to string output

    for (int row = 0; row < 4; row++) { 
        for (int col = 0; col < 13; col++) { 
            int n = tiles.grid[row][col];

            for (int k = 0; k < n; k++) {
                Tile t = {Color(row), col + 1, false};
                gridstr.push_back(tile_to_string(t));
            }
        }
    }

    for (int i = 0; i < tiles.jokers; i++) {
        gridstr.push_back("JOKER");
    }

    return gridstr;
}


// -------------------------------------------------

// sum face values
// wait is this even needed bc i can just access the indeces of the grid and sum them
// i guess this would make it simpler but we'll decide later on

// int sum_tiles() {

// }

// -------------------------------------------------

int main() {

    Tiles hand;
    Tiles board;

}