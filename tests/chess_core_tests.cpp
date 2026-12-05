#include "../src/ChessStation/ChessStation/chess.hpp"
#include <cassert>
#include <iostream>

static int perft(chess::Game game,int depth) {
    if(depth==0) return 1;
    int nodes=0;
    for(int from=0;from<64;++from) {
        for(const auto& move:game.legalMovesFrom(from)) {
            chess::Game next=game;
            assert(next.tryMove(move.from,move.to));
            nodes+=perft(next,depth-1);
        }
    }
    return nodes;
}

int main() {
    chess::Game game;
    int initial=0;
    for(int i=0;i<64;++i) initial+=(int)game.legalMovesFrom(i).size();
    assert(initial==20);
    assert(perft(game,2)==400);
    assert(game.tryMove(52,36)); // e2-e4
    assert(game.pieceAt(36)=='P');
    assert(game.sideToMove()==chess::Side::Black);
    assert(!game.tryMove(11,28)); // black pawn cannot move like a knight
    game.reset();
    assert(game.tryMove(52,36));
    assert(game.tryMove(12,28)); // e7-e5
    assert(game.tryMove(62,45)); // Ng1-f3
    assert(game.tryMove(1,18));  // Nb8-c6
    assert(game.tryMove(61,34)); // Bf1-c4
    assert(game.tryMove(6,21));  // Ng8-f6
    assert(!game.inCheck(chess::Side::White));
    std::cout << "ChessStation chess core tests passed.\n";
}
