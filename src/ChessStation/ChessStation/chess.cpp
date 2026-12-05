#include "chess.hpp"
#include <cctype>
#include <cstdlib>

namespace chess {
namespace {
bool inside(int r, int c) { return r >= 0 && r < 8 && c >= 0 && c < 8; }
int sq(int r, int c) { return r * 8 + c; }
char lowerPiece(char p) { return static_cast<char>(std::tolower(static_cast<unsigned char>(p))); }
}

bool Game::isWhite(char p) { return p >= 'A' && p <= 'Z'; }
bool Game::isBlack(char p) { return p >= 'a' && p <= 'z'; }
bool Game::isEnemy(char p, Side side) {
    return side == Side::White ? isBlack(p) : isWhite(p);
}

Game::Game() { reset(); }

void Game::reset() {
    const char start[64] = {
        'r','n','b','q','k','b','n','r',
        'p','p','p','p','p','p','p','p',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        '.','.','.','.','.','.','.','.',
        'P','P','P','P','P','P','P','P',
        'R','N','B','Q','K','B','N','R'
    };
    for (int i = 0; i < 64; ++i) board_[i] = start[i];
    turn_ = Side::White;
    enPassantSquare_ = -1;
    whiteKingSide_ = whiteQueenSide_ = true;
    blackKingSide_ = blackQueenSide_ = true;
}

char Game::pieceAt(int square) const {
    return square >= 0 && square < 64 ? board_[square] : '.';
}
Side Game::sideToMove() const { return turn_; }

int Game::kingSquare(Side side) const {
    const char king = side == Side::White ? 'K' : 'k';
    for (int i = 0; i < 64; ++i) if (board_[i] == king) return i;
    return -1;
}

bool Game::attacked(int target, Side bySide) const {
    const int tr = target / 8, tc = target % 8;
    const int pawnSourceRow = tr + (bySide == Side::White ? 1 : -1);
    for (int dc : {-1, 1}) {
        const int c = tc + dc;
        if (inside(pawnSourceRow, c)) {
            const char p = board_[sq(pawnSourceRow, c)];
            if (bySide == Side::White ? p == 'P' : p == 'p') return true;
        }
    }
    const int knightSteps[8][2] = {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}};
    for (const auto& d : knightSteps) {
        const int r = tr + d[0], c = tc + d[1];
        if (!inside(r,c)) continue;
        const char p = board_[sq(r,c)];
        if (bySide == Side::White ? p == 'N' : p == 'n') return true;
    }
    for (int dr = -1; dr <= 1; ++dr) for (int dc = -1; dc <= 1; ++dc) {
        if (!dr && !dc) continue;
        int r = tr + dr, c = tc + dc, distance = 1;
        while (inside(r,c)) {
            const char p = board_[sq(r,c)];
            if (p != '.') {
                if (bySide == Side::White ? isWhite(p) : isBlack(p)) {
                    const char kind = lowerPiece(p);
                    if (distance == 1 && kind == 'k') return true;
                    if ((dr == 0 || dc == 0) && (kind == 'r' || kind == 'q')) return true;
                    if ((dr != 0 && dc != 0) && (kind == 'b' || kind == 'q')) return true;
                }
                break;
            }
            r += dr; c += dc; ++distance;
        }
    }
    return false;
}

bool Game::inCheck(Side side) const {
    const int king = kingSquare(side);
    return king < 0 || attacked(king, side == Side::White ? Side::Black : Side::White);
}

std::vector<Move> Game::pseudoMovesFrom(int from) const {
    std::vector<Move> moves;
    if (from < 0 || from >= 64) return moves;
    const char piece = board_[from];
    if (piece == '.' || (turn_ == Side::White ? !isWhite(piece) : !isBlack(piece))) return moves;
    const int r = from / 8, c = from % 8;
    const char kind = lowerPiece(piece);
    auto add = [&](int rr, int cc, bool ep = false, bool castle = false) {
        if (!inside(rr,cc)) return;
        const int to = sq(rr,cc);
        const char target = board_[to];
        if (target != '.' && !isEnemy(target, turn_)) return;
        Move m{from,to,0,ep,castle};
        const bool promotes = kind == 'p' && (rr == 0 || rr == 7);
        if (promotes) {
            m.promotion = turn_ == Side::White ? 'Q' : 'q';
        }
        moves.push_back(m);
    };

    if (kind == 'p') {
        const int dir = turn_ == Side::White ? -1 : 1;
        const int startRow = turn_ == Side::White ? 6 : 1;
        const int one = r + dir;
        if (inside(one,c) && board_[sq(one,c)] == '.') {
            add(one,c);
            const int two = r + 2 * dir;
            if (r == startRow && board_[sq(two,c)] == '.') add(two,c);
        }
        for (int dc : {-1,1}) {
            const int rr = r + dir, cc = c + dc;
            if (!inside(rr,cc)) continue;
            const int to = sq(rr,cc);
            if (isEnemy(board_[to], turn_)) add(rr,cc);
            else if (to == enPassantSquare_) add(rr,cc,true);
        }
        return moves;
    }

    if (kind == 'n') {
        const int steps[8][2] = {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}};
        for (const auto& d : steps) add(r+d[0],c+d[1]);
        return moves;
    }

    if (kind == 'k') {
        for (int dr=-1; dr<=1; ++dr) for (int dc=-1; dc<=1; ++dc)
            if (dr || dc) add(r+dr,c+dc);
        if (turn_ == Side::White && from == 60 && !inCheck(Side::White)) {
            if (whiteKingSide_ && board_[61]=='.' && board_[62]=='.' &&
                board_[63]=='R' && !attacked(61,Side::Black) && !attacked(62,Side::Black))
                moves.push_back({60,62,0,false,true});
            if (whiteQueenSide_ && board_[59]=='.' && board_[58]=='.' && board_[57]=='.' &&
                board_[56]=='R' && !attacked(59,Side::Black) && !attacked(58,Side::Black))
                moves.push_back({60,58,0,false,true});
        }
        if (turn_ == Side::Black && from == 4 && !inCheck(Side::Black)) {
            if (blackKingSide_ && board_[5]=='.' && board_[6]=='.' &&
                board_[7]=='r' && !attacked(5,Side::White) && !attacked(6,Side::White))
                moves.push_back({4,6,0,false,true});
            if (blackQueenSide_ && board_[3]=='.' && board_[2]=='.' && board_[1]=='.' &&
                board_[0]=='r' && !attacked(3,Side::White) && !attacked(2,Side::White))
                moves.push_back({4,2,0,false,true});
        }
        return moves;
    }

    const bool diagonal = kind == 'b' || kind == 'q';
    const bool straight = kind == 'r' || kind == 'q';
    const int dirs[8][2] = {{-1,-1},{-1,1},{1,-1},{1,1},{-1,0},{1,0},{0,-1},{0,1}};
    for (int i=0; i<8; ++i) {
        if (i < 4 && !diagonal) continue;
        if (i >= 4 && !straight) continue;
        int rr=r+dirs[i][0], cc=c+dirs[i][1];
        while (inside(rr,cc)) {
            const int to=sq(rr,cc);
            if (board_[to]=='.') moves.push_back({from,to});
            else {
                if (isEnemy(board_[to],turn_)) moves.push_back({from,to});
                break;
            }
            rr+=dirs[i][0]; cc+=dirs[i][1];
        }
    }
    return moves;
}

void Game::applyUnchecked(const Move& m) {
    const char moving = board_[m.from];
    const char captured = board_[m.to];
    const int oldEp = enPassantSquare_;
    enPassantSquare_ = -1;

    if (m.enPassant) board_[m.to + (turn_ == Side::White ? 8 : -8)] = '.';
    board_[m.to] = m.promotion ? m.promotion : moving;
    board_[m.from] = '.';

    if (m.castle) {
        if (m.to == 62) { board_[61]='R'; board_[63]='.'; }
        else if (m.to == 58) { board_[59]='R'; board_[56]='.'; }
        else if (m.to == 6) { board_[5]='r'; board_[7]='.'; }
        else if (m.to == 2) { board_[3]='r'; board_[0]='.'; }
    }

    if (moving == 'K') whiteKingSide_ = whiteQueenSide_ = false;
    if (moving == 'k') blackKingSide_ = blackQueenSide_ = false;
    if (m.from == 63 || m.to == 63 || (captured=='R' && m.to==63)) whiteKingSide_ = false;
    if (m.from == 56 || m.to == 56 || (captured=='R' && m.to==56)) whiteQueenSide_ = false;
    if (m.from == 7 || m.to == 7 || (captured=='r' && m.to==7)) blackKingSide_ = false;
    if (m.from == 0 || m.to == 0 || (captured=='r' && m.to==0)) blackQueenSide_ = false;

    if (lowerPiece(moving) == 'p' && std::abs(m.to - m.from) == 16)
        enPassantSquare_ = (m.to + m.from) / 2;
    (void)oldEp;
    turn_ = turn_ == Side::White ? Side::Black : Side::White;
}

std::vector<Move> Game::legalMovesFrom(int square) const {
    std::vector<Move> legal;
    for (const Move& m : pseudoMovesFrom(square)) {
        Game next = *this;
        const Side movingSide = turn_;
        next.applyUnchecked(m);
        if (!next.inCheck(movingSide)) legal.push_back(m);
    }
    return legal;
}

bool Game::tryMove(int from, int to) {
    for (const Move& m : legalMovesFrom(from)) {
        if (m.to == to) {
            applyUnchecked(m);
            return true;
        }
    }
    return false;
}

bool Game::hasAnyLegalMove() const {
    for (int i=0; i<64; ++i) {
        if ((turn_ == Side::White && isWhite(board_[i])) ||
            (turn_ == Side::Black && isBlack(board_[i]))) {
            if (!legalMovesFrom(i).empty()) return true;
        }
    }
    return false;
}

bool Game::checkmate() const { return inCheck(turn_) && !hasAnyLegalMove(); }
bool Game::stalemate() const { return !inCheck(turn_) && !hasAnyLegalMove(); }
}
