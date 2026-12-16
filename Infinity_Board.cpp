#include "Infinity_Game.h"
#include <iostream>
#include <limits>
#include <string>

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, EMPTY) {}

bool InfinityBoard::has_three_in_line(char sym) const {
    for (int r = 0; r < 3; ++r) {
        if (board[r][0] == sym && board[r][1] == sym && board[r][2] == sym) {
            return true;
        }
    }

    for (int c = 0; c < 3; ++c) {
        if (board[0][c] == sym && board[1][c] == sym && board[2][c] == sym) {
            return true;
        }
    }

    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }

    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }

    return false;
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != EMPTY) {
        return false;
    }

    board[r][c] = sym;
    move_history.push_back({r, c});

    if (move_history.size() > 6) {
        std::pair<int, int> oldest = move_history.front();
        move_history.pop_front();
        board[oldest.first][oldest.second] = EMPTY;
    }

    n_moves = static_cast<int>(move_history.size());
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_line(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] == EMPTY) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

InfinityMinimaxPlayer::InfinityMinimaxPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {}

int InfinityMinimaxPlayer::evaluate_board(const InfinityBoard& board) const {
    char ai_sym = this->symbol;
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    bgf::Player<char> ai_dummy("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp_dummy("Opp", opp_sym, bgf::PlayerType::HUMAN);

    if (board.is_win(ai_dummy)) return 1000;
    if (board.is_win(opp_dummy)) return -1000;

    int score = 0;
    const auto& mat = board.get_board_matrix();
    if (mat[1][1] == ai_sym) score += 15;
    else if (mat[1][1] == opp_sym) score -= 15;

    const int corners[4][2] = {{0, 0}, {0, 2}, {2, 0}, {2, 2}};
    for (const auto& corner : corners) {
        if (mat[corner[0]][corner[1]] == ai_sym) score += 5;
        else if (mat[corner[0]][corner[1]] == opp_sym) score -= 5;
    }

    return score;
}

int InfinityMinimaxPlayer::minimax(InfinityBoard& board, int depth, int alpha, int beta, bool is_maximizing) const {
    char ai_sym = this->symbol;
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    bgf::Player<char> ai_dummy("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp_dummy("Opp", opp_sym, bgf::PlayerType::HUMAN);

    if (board.is_win(ai_dummy)) return 1000 + depth;
    if (board.is_win(opp_dummy)) return -1000 - depth;
    if (depth == 0) return evaluate_board(board);

    char current_sym = is_maximizing ? ai_sym : opp_sym;
    auto moves = board.get_valid_moves(current_sym);
    if (moves.empty()) return 0;

    if (is_maximizing) {
        int max_eval = -100000;
        for (const auto& m : moves) {
            InfinityBoard next_board = board;
            next_board.update_board(m);
            int eval = minimax(next_board, depth - 1, alpha, beta, false);
            max_eval = std::max(max_eval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return max_eval;
    } else {
        int min_eval = 100000;
        for (const auto& m : moves) {
            InfinityBoard next_board = board;
            next_board.update_board(m);
            int eval = minimax(next_board, depth - 1, alpha, beta, true);
            min_eval = std::min(min_eval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return min_eval;
    }
}

std::optional<bgf::Move<char>> InfinityMinimaxPlayer::choose_move() {
    const auto* base_board = dynamic_cast<const InfinityBoard*>(this->get_board_ptr());
    if (!base_board) return std::nullopt;

    auto moves = base_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -100000;
    bgf::Move<char> best_move = moves[0];

    for (const auto& m : moves) {
        InfinityBoard sim_board = *base_board;
        sim_board.update_board(m);
        int score = minimax(sim_board, max_depth - 1, -100000, 100000, false);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

InfinityConsoleUI::InfinityConsoleUI() = default;

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    auto create_player = [&](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<InfinityMinimaxPlayer>(name, symbol, 6);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
