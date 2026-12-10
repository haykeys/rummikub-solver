// Minimal Rummikub player in C++17 (per-turn mode): parse the JSON turn,
// always draw. Just the I/O skeleton — replace the reply with your strategy.
// Uses the vendored nlohmann/json single header (MIT, see vendor/).
// See docs/PROTOCOL.md for the full protocol.
#include <iostream>

#include "tiles.cpp"
#include "move.cpp"
#include "validator.cpp"

#include "vendor/nlohmann/json.hpp"

using json = nlohmann::json;
using namespace std;

// main reads input json
// build board
// build hand

// call solver?
// initial meld
// moves after initial meld
// 




int main() {

    json turn;
    std::cin >> turn;  // the whole turn is one JSON document

    // turn["hand"], turn["board"], turn["you_melded"], ... — your algorithm here.
    
    // loop through all elements in "hand" and put them in hand grid
    auto hand_strs  = turn["hand"].get<vector<string>>();

    for (string tile : hand_strs) {
        parse_tile(tile, t);
        add_tile(hand, t);
    }

    // -------------------------------------------------

    // hand and board

    // if initial meld == false
    if (turn["you_melded"] == false) {
    
    }
        // move = solve initial meld (call funciton) -- use try & catch (fail anywhere = draw one)

    // after melding
        // move = after meld

    // if move is None
        // draw

    // validate move
    // print output (either draw or valid move)

    // -------------------------------------------------


    // Debug output goes to stderr, never stdout:
    std::cerr << "hand has " << turn["hand"].size() << " tiles\n";

    // Reply on stdout: exactly one JSON document. This starter always draws.
    std::cout << json({{"draw", true}}).dump() << std::endl;
    return 0;
}
