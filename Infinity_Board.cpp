#include "Infinity_Game.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, EMPTY) {}

bool InfinityBoard::has_three_in_line(char sym) const {
    for (int r = 0; r < 3; ++r) {
        if (board[r][0] == sym && board[r][1] == sym && board[r][2] == sym) {
            return true;
        }
    }

    for (int c = 0; c < 3; ++c) {
        if (board[0][c] == sym && board[1][c] == sym && board[2][c] == sym) {
            return true;
        }
    }

    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }

    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }

    return false;
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != EMPTY) {
        return false;
    }

    board[r][c] = sym;
    move_history.push_back({r, c});

    if (move_history.size() > 6) {
        pair<int, int> oldest = move_history.front();
        move_history.pop_front();
        board[oldest.first][oldest.second] = EMPTY;
    }

    n_moves = static_cast<int>(move_history.size());
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_line(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) {
        return false;
    }
    return false;
}

unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return make_unique<InfinityBoard>(*this);
}