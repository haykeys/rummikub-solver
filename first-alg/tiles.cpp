// 


#include <iostream>
#include <string>
#include "vendor/nlohmann/json.hpp"

using json = nlohmann::json;
using namespace std;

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

// parse tile, tile to string (as represented in game, bc this 2d array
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

    if (number < 0 || number > 13) {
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

int main() {

    Tiles hand;
    Tiles board;


}