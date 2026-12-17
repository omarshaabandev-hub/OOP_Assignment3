#include "Word_Tic_Tac_Toe.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>

WordBoard::WordBoard(const std::string& dictionary_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dictionary_file);
}

void WordBoard::load_dictionary(const std::string& file_name) {
    std::ifstream file(file_name);
    if (!file) {
        throw std::runtime_error("Cannot open dic.txt. Put it beside the game executable.");
    }

    std::string word;
    while (file >> word) {
        if (word.size() != 3) continue;
        for (char& ch : word) {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        dictionary.insert(word);
    }
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();
    const char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(row, col) || board[row][col] != BLANK || letter < 'A' || letter > 'Z') {
        return false;
    }

    last_mover = n_moves % 2;
    board[row][col] = letter;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();

    if (!in_bounds(row, col) || board[row][col] == BLANK) return false;

    board[row][col] = BLANK;
    --n_moves;
    last_mover = (n_moves == 0) ? -1 : (n_moves - 1) % 2;
    return true;
}

bool WordBoard::line_has_word(const std::array<char, 3>& line) const {
    if (line[0] == BLANK || line[1] == BLANK || line[2] == BLANK) return false;
    return dictionary.find(std::string(line.begin(), line.end())) != dictionary.end();
}

bool WordBoard::has_word() const {
    for (int i = 0; i < 3; ++i) {
        if (line_has_word({board[i][0], board[i][1], board[i][2]})) return true;
        if (line_has_word({board[0][i], board[1][i], board[2][i]})) return true;
    }

    if (line_has_word({board[0][0], board[1][1], board[2][2]})) return true;
    if (line_has_word({board[0][2], board[1][1], board[2][0]})) return true;
    return false;
}

std::string WordBoard::get_winning_word() const {
    const auto find_in_line = [this](const std::array<char, 3>& line) {
        return line_has_word(line) ? std::string(line.begin(), line.end()) : std::string();
    };

    for (int i = 0; i < 3; ++i) {
        std::string word = find_in_line({board[i][0], board[i][1], board[i][2]});
        if (!word.empty()) return word;
        word = find_in_line({board[0][i], board[1][i], board[2][i]});
        if (!word.empty()) return word;
    }

    std::string word = find_in_line({board[0][0], board[1][1], board[2][2]});
    if (!word.empty()) return word;
    return find_in_line({board[0][2], board[1][1], board[2][0]});
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    const char id = player.get_symbol();
    const int player_index = (id == '1') ? 0 : (id == '2' ? 1 : -1);
    return has_word() && last_mover == player_index;
}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_word();
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves) * 26);

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (board[row][col] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; ++letter) {
                    moves.emplace_back(row, col, letter);
                }
            }
        }
    }
    return moves;
}

int WordBoard::get_last_mover() const {
    return last_mover;
}

int WordBoard::count_one_letter_completions() const {
    int count = 0;
    const auto count_line = [this, &count](std::array<char, 3> line) {
        int blank_index = -1;
        int blanks = 0;
        for (int i = 0; i < 3; ++i) {
            if (line[i] == BLANK) {
                blank_index = i;
                ++blanks;
            }
        }
        if (blanks != 1) return;

        for (char letter = 'A'; letter <= 'Z'; ++letter) {
            line[blank_index] = letter;
            if (dictionary.find(std::string(line.begin(), line.end())) != dictionary.end()) {
                ++count;
            }
        }
    };

    for (int i = 0; i < 3; ++i) {
        count_line({board[i][0], board[i][1], board[i][2]});
        count_line({board[0][i], board[1][i], board[2][i]});
    }
    count_line({board[0][0], board[1][1], board[2][2]});
    count_line({board[0][2], board[1][1], board[2][0]});
    return count;
}

WordSmartAI::WordSmartAI(std::string name, char player_id, bool varyAgainstAI)
    : bgf::Player<char>(std::move(name), player_id, bgf::PlayerType::AI),
      varyAgainstAI_(varyAgainstAI) {
}

int WordSmartAI::minimax(WordBoard& board, int depth, bool maximizing,
                         int alpha, int beta) const {
    if (board.has_word()) {
        return board.get_last_mover() == ((this->symbol == '1') ? 0 : 1)
            ? 1000 - depth : -1000 + depth;
    }

    if (board.get_n_moves() == 9) return 0;
    if (depth == 0) return board.count_one_letter_completions();

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : board.get_valid_moves(this->symbol)) {
            board.update_board(move);
            best = std::max(best, minimax(board, depth - 1, false, alpha, beta));
            board.undo_move(move);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }

    int best = std::numeric_limits<int>::max();
    const char opponent_id = (this->symbol == '1') ? '2' : '1';
    for (const auto& move : board.get_valid_moves(opponent_id)) {
        board.update_board(move);
        best = std::min(best, minimax(board, depth - 1, true, alpha, beta));
        board.undo_move(move);
        beta = std::min(beta, best);
        if (beta <= alpha) break;
    }
    return best;
}

std::optional<bgf::Move<char>> WordSmartAI::choose_move() {
    const auto* original = dynamic_cast<const WordBoard*>(this->get_board_ptr());
    if (!original) return std::nullopt;

    WordBoard simulation = *original;
    const auto candidates = simulation.get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    // Add variety only in AI-vs-AI games; AI-vs-human stays fully strategic.
    static thread_local std::mt19937 rng(std::random_device{}());
    if (varyAgainstAI_) {
        std::uniform_int_distribution<int> chance(1, 3);
        if (chance(rng) == 1) {
            std::uniform_int_distribution<std::size_t> pick(0, candidates.size() - 1);
            return candidates[pick(rng)];
        }
    }

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move;
    int alpha = std::numeric_limits<int>::min();
    const int beta = std::numeric_limits<int>::max();

    for (const auto& move : candidates) {
        simulation.update_board(move);
        const int score = minimax(simulation, 1, false, alpha, beta);
        simulation.undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
            alpha = std::max(alpha, best_score);
        }
    }
    return best_move;
}

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char id) -> std::shared_ptr<bgf::Player<char>> {
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, id);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<WordSmartAI>(name, id);
        }
        return std::make_shared<bgf::Player<char>>(name, id, bgf::PlayerType::HUMAN);
    };

    return {create_player("Player 1", '1'), create_player("Player 2", '2')};
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    char letter;

    std::cout << "\n" << player.get_name() << " (Player " << player.get_symbol()
              << "), enter row (0-2), column (0-2), and letter (A-Z): ";

    while (!(std::cin >> row >> col >> letter) || row < 0 || row > 2 || col < 0 || col > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row, column, and a letter: ";
    }

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    if (letter < 'A' || letter > 'Z') return std::nullopt;
    return bgf::Move<char>(row, col, letter);
}
