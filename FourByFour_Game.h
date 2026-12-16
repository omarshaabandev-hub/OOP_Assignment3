#ifndef GAME7_FOURBYFOUR_GAME_H
#define GAME7_FOURBYFOUR_GAME_H

#include "BoardGame_Framework.h"

class FourByFourBoard : public bgf::Board<char> {
public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class FourByFourMinimaxPlayer : public bgf::Player<char> {
private:
    int max_depth;
    int minimax(FourByFourBoard& board, int depth, int alpha, int beta, bool is_maximizing) const;
    int evaluate_board(const FourByFourBoard& board) const;

public:
    FourByFourMinimaxPlayer(std::string name, char symbol, int depth = 5);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
    FourByFourConsoleUI();
};

#endif //GAME7_FOURBYFOUR_GAME_H
