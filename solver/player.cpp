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

    Tiles hand;
    Tile t;

    for (string tile : hand_strs) {
        if (parse_tile(tile, t)) add_tile(hand, t);
    }

    // strings to tiles
    vector<vector<Tile>> board_tiles;

    for (const auto& set_strs : board) { // each set of tiles
        vector<Tile> s; 
        for (const string& str : set_strs) { // each tile in set
            Tile a;
            if (parse_tile(str, a)) s.push_back(a);
        }
        board_tiles.push_back(s);
    } 


    auto sets = solver(hand, melded, T);

    for (const auto& s : sets) {
        for (const Tile& x : s) {
            remove_tile(hand, x);
        }
        board_tiles.push_back(s);
    }

    int added = 0;
    if (melded) {
        added = add_to_board(board_tiles, hand);
    }
    
    if (sets.empty() && added == 0) {
        cout << json({{"draw", true}}).dump() << endl;
        return 0;
    }


    vector<vector<string>> out_board;

    for (const auto& s : board_tiles) {
        vector<string> strs;
        for (const Tile& x : s) {
            strs.push_back(tile_to_string(x));
        }
        out_board.push_back(strs);
    }

    json out = {
        {"board", out_board},
        {"hand", tiles_to_string(hand)}

    };

    cout << out.dump() << endl;
    cerr << "hand has " << turn["hand"].size() << " tiles\n"; 
    return 0;
}
