#pragma once

#include "BoardGame_Framework.h"
#include <array>                 
#include <memory>                
#include <optional>              
#include <string>                
#include <vector>                 

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;


    bool number_is_used(int number) const;


    bool is_correct_parity(int number) const;


    bool line_has_sum_15(int a, int b, int c) const;

public:
    NumericalBoard();


    bool update_board(const bgf::Move<int>& move) override;


    bool undo_move(const bgf::Move<int>& move) override;


    bool is_win(const bgf::Player<int>& player) const override;


    bool is_draw(const bgf::Player<int>& player) const override;


    std::unique_ptr<bgf::Board<int>> clone() const override;


    std::vector<bgf::Move<int>> get_valid_moves(int player_symbol) const override;
};

class NumericalAIPlayer : public bgf::Player<int> {
private:

    int minimax(bgf::Board<int>& simulated_board, int depth) const;


    int opponent_symbol() const;

public:
    NumericalAIPlayer(std::string name, int player_symbol);


    std::optional<bgf::Move<int>> choose_move() override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();


    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;


    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
