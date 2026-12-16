#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char EMPTY = ' ';
    static constexpr char OUTSIDE = '#';

    bool is_in_diamond(int r, int c) const;

public:
    DiamondBoard();

    bool is_valid_cell(int r, int c) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondAIPlayer : public bgf::Player<char> {
private:
    char get_opponent(char sym) const;
    int score_move(const bgf::Board<char>& board_copy, const bgf::Move<char>& move) const;

public:
    DiamondAIPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};