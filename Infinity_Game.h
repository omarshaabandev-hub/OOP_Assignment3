#pragma once

#include "BoardGame_Framework.h"
#include <algorithm>
#include <array>
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char EMPTY = ' ';
    std::deque<std::pair<int, int>> move_history;

    bool has_three_in_line(char sym) const;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityMinimaxPlayer : public bgf::Player<char> {
private:
    int max_depth;
    int minimax(InfinityBoard& board, int depth, int alpha, int beta, bool is_maximizing) const;
    int evaluate_board(const InfinityBoard& board) const;

public:
    InfinityMinimaxPlayer(std::string name, char symbol, int depth = 6);
    std::optional<bgf::Move<char>> choose_move() override;
};

class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
