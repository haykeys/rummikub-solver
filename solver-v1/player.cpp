// Minimal Rummikub player in C++17 (per-turn mode): parse the JSON turn,
// always draw. Just the I/O skeleton — replace the reply with your strategy.
// Uses the vendored nlohmann/json single header (MIT, see vendor/).
// See docs/PROTOCOL.md for the full protocol.
#include <iostream>
#include <string>

#include "tiles.cpp"
#include "move.cpp"

#include "vendor/nlohmann/json.hpp"

using json = nlohmann::json;
using namespace std;


int main() {

    json turn;
    std::cin >> turn;  // the whole turn is one JSON document
    
    auto hand_strs  = turn["hand"].get<vector<string>>();
    bool melded = turn["you_melded"].get<bool>();
    int T = turn["limits"]["max_cores"].get<int>();
    auto board = turn["board"].get<vector<vector<string>>>();
    //auto hand = turn["hand"].get<vector<vector<string>>>();

    Tiles hand;
    Tile t;

    auto sets = solver(hand, melded, T);


    if (sets.empty()) {
        cout << json({{"draw", true}}).dump() << endl;
        return 0;
    }

    for (string tile : hand_strs) {
        parse_tile(tile, t);
        add_tile(hand, t);
    }

    for (const auto& s : sets) {
        vector<string> strs;
        for (const Tile& x : s) {
            remove_tile(hand, x);
            strs.push_back(tile_to_string(x));
        }
        board.push_back(strs);
    }

    json out = {
        {"board", board},
        {"hand", tiles_to_string(hand)}

    };

    cout << out.dump() << endl;
    cerr << "hand has " << turn["hand"].size() << " tiles\n"; 
    return 0;

    // Debug output goes to stderr, never stdout:  
}
