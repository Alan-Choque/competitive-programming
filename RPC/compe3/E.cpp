#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;


bool solve(int pieces_left, vector<string>& path) {
    if (pieces_left == 1) return true;   
    vector<Move> moves = generate_all_valid_captures();
    sort(moves.begin(), moves.end()); // Orden lexicográfico
    for (Move m : moves) {
        apply_move(m);
        path.push_back(m.to_string());
        if (solve(pieces_left - 1, path)) return true;
        path.pop_back();
        undo_move(m);
    }
    return false;
}


