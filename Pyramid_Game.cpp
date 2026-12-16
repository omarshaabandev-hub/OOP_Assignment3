#include "Pyramid_Game.h"
#include <iostream>

// ==================== PyramidBoard ====================

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, ' ') {
    // قفل الخانات الـ 6 اللي بره الهرم
    board[0][0] = board[0][1] = board[0][3] = board[0][4] = '#';
    board[1][0] = board[1][4] = '#';
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // التأكد إن الإحداثيات جوه الحدود والخانة فاضية (ليست '#' ولا محجوزة)
    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    // الـ 4 خطوط الأفقية
    if (board[1][1] == sym && board[1][2] == sym && board[1][3] == sym) return true;
    if (board[2][0] == sym && board[2][1] == sym && board[2][2] == sym) return true;
    if (board[2][1] == sym && board[2][2] == sym && board[2][3] == sym) return true;
    if (board[2][2] == sym && board[2][3] == sym && board[2][4] == sym) return true;

    // الخط الرأسي الأوسط
    if (board[0][2] == sym && board[1][2] == sym && board[2][2] == sym) return true;

    // القطر الأيسر والقطر الأيمن
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) return true;
    if (board[0][2] == sym && board[1][3] == sym && board[2][4] == sym) return true;

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_win(player));
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] == ' ') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

void PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (in_bounds(x, y) && board[x][y] != ' ' && board[x][y] != '#') {
        board[x][y] = ' ';
        n_moves--;
    }
}

// ==================== PyramidConsoleUI ====================

std::vector<std::unique_ptr<bgf::Player<char>>> PyramidConsoleUI::setup_players() {
    std::vector<std::unique_ptr<bgf::Player<char>>> players;
    char symbols[2] = {'X', 'O'};

    for (int i = 0; i < 2; ++i) {
        std::string name;
        int choice;

        std::cout << "Enter Player " << (i + 1) << " (" << symbols[i] << ") name: ";
        std::cin >> name;

        std::cout << "Choose Player " << (i + 1) << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n"
                  << "Choice: ";
        std::cin >> choice;

        if (choice == 2) {
            players.push_back(std::make_unique<bgf::RandomPlayer<char>>(name, symbols[i]));
        } else {
            players.push_back(std::make_unique<bgf::Player<char>>(name, symbols[i]));
        }
    }

    return players;
}

bgf::Move<char> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (x y): ";
    std::cin >> x >> y;
    return bgf::Move<char>(x, y, player.get_symbol());
}
