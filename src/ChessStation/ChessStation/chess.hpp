#pragma once
#include <array>
#include <vector>

namespace chess {
enum class Side { White, Black };

struct Move {
    int from;
    int to;
    char promotion = 0;
    bool enPassant = false;
    bool castle = false;
};

class Game {
public:
    Game();
    void reset();
    char pieceAt(int square) const;
    Side sideToMove() const;
    std::vector<Move> legalMovesFrom(int square) const;
    bool tryMove(int from, int to);
    bool inCheck(Side side) const;
    bool checkmate() const;
    bool stalemate() const;

private:
    std::array<char, 64> board_{};
    Side turn_ = Side::White;
    int enPassantSquare_ = -1;
    bool whiteKingSide_ = true, whiteQueenSide_ = true;
    bool blackKingSide_ = true, blackQueenSide_ = true;

    static bool isWhite(char piece);
    static bool isBlack(char piece);
    static bool isEnemy(char piece, Side side);
    int kingSquare(Side side) const;
    bool attacked(int square, Side bySide) const;
    std::vector<Move> pseudoMovesFrom(int square) const;
    void applyUnchecked(const Move& move);
    bool hasAnyLegalMove() const;
};
}
