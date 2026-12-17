#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;
    int last_mover = -1;

    void load_dictionary(const std::string& file_name);
    bool line_has_word(const std::array<char, 3>& line) const;

public:
    explicit WordBoard(const std::string& dictionary_file = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char player_id) const override;

    bool has_word() const;
    std::string get_winning_word() const;
    int get_last_mover() const;
    int count_one_letter_completions() const;
};

class WordSmartAI : public bgf::Player<char> {
private:
    bool varyAgainstAI_ = false;
    int minimax(WordBoard& board, int depth, bool maximizing,
                int alpha, int beta) const;

public:
    WordSmartAI(std::string name, char player_id, bool varyAgainstAI = false);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
