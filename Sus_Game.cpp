#include "SUS_Game.h"
#include <limits>
#include <algorithm>
using namespace std;
SusBoard::SusBoard()
    : bgf::Board<char>(3, 3, BLANK) {}

bool SusBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || (sym !='S' && sym !='U')) {
        return false;
    }
int before=count_sus();
    board[x][y] = sym;
    int after=count_sus();
    int idx=0;
    if (sym =='S') {
         idx = 0;
    } else if (sym =='U') {
         idx = 1;
    }
    scores[idx] += after - before;
    ++n_moves;
    return true;
}
int SusBoard::count_sus() const {
    int count = 0;
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') {
        count++;
          }
          if  (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') {
            count++;
            }
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
        count++;
    }

        if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
        count++;
          }
    return count;
}

bool SusBoard::is_win(const bgf::Player<char>& player) const {
    int me=0;
    if (player.get_symbol()=='S'){me=0;}
    else if (player.get_symbol()=='U'){me=1;}
    int opp=1-me;
    if ( scores[me] > scores[opp] && n_moves ==9 ) {
        return true;
    }
    else return false;
}
bool SusBoard::is_lose(const bgf::Player<char>& player) const {
    int me=0;
    if (player.get_symbol()=='S'){me=0;}
    else if (player.get_symbol()=='U'){me=1;}
    int opp=1-me;
    if ( scores[me] < scores[opp] && n_moves ==9 ) {
        return true;
    }
    else return false;
}

bool SusBoard::is_draw(const bgf::Player<char>& player) const {
    int me=0;
    if (player.get_symbol()=='S'){me=0;}
    else if (player.get_symbol()=='U'){me=1;}
    int opp=1-me;
    if ( scores[me] == scores[opp] && n_moves ==9 ) {
        return true;
    }
    else return false;
}
std::vector<bgf::Move<char>> SusBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
std::unique_ptr<bgf::Board<char>> SusBoard::clone() const {
    return std::make_unique<SusBoard>(*this);
}
bool SusBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    char sym = board[x][y];
    int before=count_sus();
    board[x][y] = BLANK;
    int after=count_sus();
    int idx=0;
    if (sym =='S') {
        idx = 0;
    } else if (sym =='U') {
        idx = 1;
    }
    scores[idx] -= before - after;
    --n_moves;
    return true;
}
SusMinimaxPlayer::SusMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char SusMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SusMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    if (sim_board.get_n_moves() == 9) {
        bgf::Player<char> me_probe("me", this->symbol, bgf::PlayerType::AI);
        if (sim_board.is_win(me_probe))  return 10 - depth;
        if (sim_board.is_lose(me_probe)) return depth - 10;
        return 0;
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best = std::max(best, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best = std::min(best, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> SusMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    auto sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    auto candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}