#pragma once
#include "BoardGame_Framework.h"
#include <memory>
#include <vector>
#include <string>
#include <optional>
using namespace std;

class Four_in_a_row : public bgf::Board<char> {
    private:
    static constexpr char BLANK = ' ';
    bool has_four(char s) const;
    public:
    Four_in_a_row();
        bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class FourSmartPlayer : public bgf::Player<char> {
    private:
    bool wins_with( bgf::Board<char>&, const bgf::Move<char>&,char s) const ;
    public:
    FourSmartPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;

};