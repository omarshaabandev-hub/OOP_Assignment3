#include "Diamond_Game.h"
#include <tuple>
#include <vector>
#include <string>
#include <memory>

using namespace std;

namespace {

bool check_line(const bgf::Board<char>& b,
                int start_r, int start_c,
                int dr, int dc,
                int length, char sym) {
    for (int i = 0; i < length; ++i) {
        int r = start_r + i * dr;
        int c = start_c + i * dc;
        if (!b.in_bounds(r, c) || b.get_cell(r, c) != sym) {
            return false;
        }
    }
    return true;
}

bool find_line(const bgf::Board<char>& b, int length, char sym,
               string& out_dir) {
    vector<tuple<int, int, string>> directions = {
        make_tuple(0, 1, "horizontal"),
        make_tuple(1, 0, "vertical"),
        make_tuple(1, 1, "diagonal"),
        make_tuple(1, -1, "anti-diagonal")
    };

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            for (const auto& dir : directions) {
                int dr = get<0>(dir);
                int dc = get<1>(dir);
                string dir_name = get<2>(dir);

                if (check_line(b, r, c, dr, dc, length, sym)) {
                    out_dir = dir_name;
                    return true;
                }
            }
        }
    }
    return false;
}

char opponent_symbol(char sym) {
    return (sym == 'X') ? 'O' : 'X';
}

bool would_win_after_move(const bgf::Board<char>& board,
                          const bgf::Move<char>& move,
                          char sym) {
    auto copy_board = board.clone();
    if (!copy_board || !copy_board->update_board(move)) {
        return false;
    }

    bgf::Player<char> temp_player("Temp", sym, bgf::PlayerType::AI);
    return copy_board->is_win(temp_player);
}

} // namespace

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, EMPTY) {
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (!is_in_diamond(r, c)) {
                board[r][c] = OUTSIDE;
            }
        }
    }
}

bool DiamondBoard::is_in_diamond(int r, int c) const {
    if (!in_bounds(r, c)) {
        return false;
    }
    int dr = (r >= 2) ? (r - 2) : (2 - r);
    int dc = (c >= 2) ? (c - 2) : (2 - c);
    return (dr + dc) <= 2;
}

bool DiamondBoard::is_valid_cell(int r, int c) const {
    return is_in_diamond(r, c);
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!is_in_diamond(r, c) || board[r][c] != EMPTY) {
        return false;
    }

    board[r][c] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!is_in_diamond(r, c) || board[r][c] == EMPTY || board[r][c] == OUTSIDE) {
        return false;
    }

    board[r][c] = EMPTY;
    if (n_moves > 0) {
        --n_moves;
    }
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    string dir3;
    string dir4;

    if (!find_line(*this, 3, sym, dir3)) {
        return false;
    }
    if (!find_line(*this, 4, sym, dir4)) {
        return false;
    }

    return dir3 != dir4;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) {
        return false;
    }
    return n_moves >= 13;
}

unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return make_unique<DiamondBoard>(*this);
}

vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (is_in_diamond(r, c) && board[r][c] == EMPTY) {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }

    return moves;
}

DiamondAIPlayer::DiamondAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
    const bgf::Board<char>* b = get_board_ptr();
    if (!b) {
        return nullopt;
    }

    char me = get_symbol();
    char opp = opponent_symbol(me);

    vector<bgf::Move<char>> my_moves = b->get_valid_moves(me);
    if (my_moves.empty()) {
        return nullopt;
    }

    for (const auto& m : my_moves) {
        if (would_win_after_move(*b, m, me)) {
            return m;
        }
    }

    for (const auto& m : my_moves) {
        bgf::Move<char> block_move(m.get_x(), m.get_y(), opp);
        if (would_win_after_move(*b, block_move, opp)) {
            return m;
        }
    }

    for (const auto& m : my_moves) {
        if (m.get_x() == 2 && m.get_y() == 2) {
            return m;
        }
    }

    return my_moves.front();
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(2) {}

array<shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    char symbols[2] = {'X', 'O'};
    string labels[2] = {"Player 1 (X)", "Player 2 (O)"};
    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::AI) {
            players[i] = make_shared<DiamondAIPlayer>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1;
    int c = -1;

    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and col (0..4): ";

    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}