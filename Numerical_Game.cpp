#include "Numerical_Game.h"     
#include <algorithm>             
#include <iostream>              
#include <limits>                
#include <utility>    
using namespace std;           
//  ==================== NumericalBoard ====================
NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}
bool NumericalBoard::number_is_used(int number) const {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (board[row][col] == number) {
                return true;
            }
        }
    }
    return false;
}
bool NumericalBoard::is_correct_parity(int number) const {
    if (n_moves % 2 == 0) {
        return number % 2 == 1;
    }
    return number % 2 == 0;
}
bool NumericalBoard::line_has_sum_15(int a, int b, int c) const {
    return a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15);
}
bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int row = move.get_x();
    int col = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(row, col)) {
        return false;
    }

    if (board[row][col] != BLANK) {
        return false;
    }

    if (number < 1 || number > 9) {
        return false;
    }

    if (number_is_used(number)) {
        return false;
    }

    if (!is_correct_parity(number)) {
        return false;
    }

    board[row][col] = number;
    ++n_moves;
    return true;
}
bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int row = move.get_x();
    int col = move.get_y();

    if (!in_bounds(row, col) || board[row][col] != move.get_symbol()) {
        return false;
    }

    board[row][col] = BLANK;
    --n_moves;
    return true;
}
bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    (void)player;

    for (int i = 0; i < 3; ++i) {
        if (line_has_sum_15(board[i][0], board[i][1], board[i][2])) {
            return true;
        }

        if (line_has_sum_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    if (line_has_sum_15(board[0][0], board[1][1], board[2][2])) {
        return true;
    }

    if (line_has_sum_15(board[0][2], board[1][1], board[2][0])) {
        return true;
    }

    return false;
}
bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}
unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return make_unique<NumericalBoard>(*this);
}
vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int player_symbol) const {
    vector<bgf::Move<int>> moves;

    if (player_symbol != 1 && player_symbol != 2) {
        return moves;
    }

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (board[row][col] != BLANK) {
                continue;
            }

            for (int number = 1; number <= 9; ++number) {
                bool belongs_to_player = (player_symbol == 1)
                    ? (number % 2 == 1)
                    : (number % 2 == 0);

                if (belongs_to_player && !number_is_used(number)) {
                    moves.emplace_back(row, col, number);
                }
            }
        }
    }

    return moves;
}
//  ==================== NumericalAIPlayer ====================
NumericalAIPlayer::NumericalAIPlayer(string name, int player_symbol)
    : bgf::Player<int>(move(name), player_symbol, bgf::PlayerType::AI) {
}
int NumericalAIPlayer::opponent_symbol() const {
    return (this->symbol == 1) ? 2 : 1;
}
int NumericalAIPlayer::minimax(bgf::Board<int>& simulated_board, int depth) const {
    bgf::Player<int> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<int> opponent_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (simulated_board.is_win(self_probe)) {
        int last_player_symbol = (simulated_board.get_n_moves() % 2 == 1) ? 1 : 2;
        return (last_player_symbol == this->symbol) ? (10 - depth) : (depth - 10);
    }

    if (simulated_board.is_draw(self_probe)) {
        return 0;
    }

    bool maximizing = (simulated_board.get_n_moves() % 2 == 0)
        ? (this->symbol == 1)
        : (this->symbol == 2);

    int current_player_symbol = (simulated_board.get_n_moves() % 2 == 0) ? 1 : 2;
    vector<bgf::Move<int>> moves = simulated_board.get_valid_moves(current_player_symbol);

    if (moves.empty()) {
        return 0;
    }

    if (maximizing) {
        int best_score = numeric_limits<int>::min();

        for (const auto& move : moves) {
            if (!simulated_board.update_board(move)) {
                continue;
            }

            int score = minimax(simulated_board, depth + 1);
            simulated_board.undo_move(move);
            best_score = max(best_score, score);
        }

        return best_score;
    }

    int best_score = numeric_limits<int>::max();

    for (const auto& move : moves) {
        if (!simulated_board.update_board(move)) {
            continue;
        }

        int score = minimax(simulated_board, depth + 1);
        simulated_board.undo_move(move);
        best_score = min(best_score, score);
    }

    return best_score;
}
optional<bgf::Move<int>> NumericalAIPlayer::choose_move() {
    const bgf::Board<int>* original_board = this->get_board_ptr();

    if (!original_board) {
        return nullopt;
    }

    unique_ptr<bgf::Board<int>> simulated_board = original_board->clone();

    if (!simulated_board) {
        return nullopt;
    }

    vector<bgf::Move<int>> candidates = simulated_board->get_valid_moves(this->symbol);

    if (candidates.empty()) {
        return nullopt;
    }

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<int>> best_move = nullopt;

    for (const auto& move : candidates) {
        if (!simulated_board->update_board(move)) {
            continue;
        }

        int score = minimax(*simulated_board, 1);
        simulated_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
//  ==================== NumericalConsoleUI ====================
NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}
array<shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const string& label, int player_symbol)
        -> shared_ptr<bgf::Player<int>> {

        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<int>>(name, player_symbol);

        case bgf::PlayerType::AI:
            return make_shared<NumericalAIPlayer>(name, player_symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<int>>(name, player_symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1 (Odd numbers)", 1),
        create_player("Player 2 (Even numbers)", 2)
    };
}
optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int row, col, number;

    cout << "\n" << player.get_name();
    if (player.get_symbol() == 1) {
        cout << " (Odd: 1, 3, 5, 7, 9)";
    }
    else {
        cout << " (Even: 2, 4, 6, 8)";
    }

    cout << " - Enter row, column, and number (0-2 for row/column): ";

    while (!(cin >> row >> col >> number)
        || row < 0 || row > 2
        || col < 0 || col > 2
        || number < 1 || number > 9) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter row and column from 0 to 2, and number from 1 to 9: ";
    }

    return bgf::Move<int>(row, col, number);
}
