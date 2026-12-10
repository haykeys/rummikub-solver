// 


#include <iostream>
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
    int count[4][13] = {}; // represented as grid; containing number of each tile
    int jokers = 0; // count jokers
};

// -------------------------------------------------

// parse tile, tile to string (as represented in game, bc this 2d array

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

    return true;
}

// -------------------------------------------------

// add tile, remove tile
void add_tile(loc, t) {

}

void remove_tile {


}


// -------------------------------------------------

// representation is so that we can look at our tiles more efficiently)

int main() {

    Tiles hand;
    Tiles board;


}