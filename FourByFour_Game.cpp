#include "FourByFour_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>


FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, ' ') {
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool FourByFourBoard::update_board(const bgf::Move<char> &move) {
    if (!move.has_origin()) return false;

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[from_x][from_y] != sym || board[to_x][to_y] != ' ') return false;
    if (std::abs(to_x - from_x) + std::abs(to_y - from_y) != 1) return false;

    board[from_x][from_y] = ' ';
    board[to_x][to_y] = sym;
    n_moves++;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char> &player) const {
    char sym = player.get_symbol();

    // Check rows and columns
    for (int i = 0; i < 4; ++i) {
        for (int start = 0; start <= 1; ++start) {
            if (board[i][start] == sym && board[i][start + 1] == sym && board[i][start + 2] == sym)
                return true;
            if (board[start][i] == sym && board[start + 1][i] == sym && board[start + 2][i] == sym)
                return true;
        }
    }

    // Check main and sub-diagonals (top-left to bottom-right)
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym)
                return true;
        }
    }

    // Check anti-diagonals (top-right to bottom-left)
    for (int r = 0; r <= 1; ++r) {
        for (int c = 2; c <= 3; ++c) {
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym)
                return true;
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char> &player) const {
    return false;
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == symbol) {
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dx[d];
                    int nc = c + dy[d];
                    if (in_bounds(nr, nc) && board[nr][nc] == ' ') {
                        moves.emplace_back(nr, nc, symbol, r, c);
                    }
                }
            }
        }
    }

    return moves;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}


FourByFourMinimaxPlayer::FourByFourMinimaxPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {}

int FourByFourMinimaxPlayer::evaluate_board(const FourByFourBoard& board) const {
    char ai_sym = this->symbol;
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    bgf::Player<char> ai_dummy("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp_dummy("Opp", opp_sym, bgf::PlayerType::HUMAN);

    if (board.is_win(ai_dummy)) return 1000;
    if (board.is_win(opp_dummy)) return -1000;

    int score = 0;
    const auto& mat = board.get_board_matrix();
    for (int r = 1; r <= 2; ++r) {
        for (int c = 1; c <= 2; ++c) {
            if (mat[r][c] == ai_sym) score += 10;
            else if (mat[r][c] == opp_sym) score -= 10;
        }
    }
    return score;
}

int FourByFourMinimaxPlayer::minimax(FourByFourBoard& board, int depth, int alpha, int beta, bool is_maximizing) const {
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
            auto next_board = board;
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
            auto next_board = board;
            next_board.update_board(m);
            int eval = minimax(next_board, depth - 1, alpha, beta, true);
            min_eval = std::min(min_eval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return min_eval;
    }
}

std::optional<bgf::Move<char>> FourByFourMinimaxPlayer::choose_move() {
    const auto* base_board = dynamic_cast<const FourByFourBoard*>(this->get_board_ptr());
    if (!base_board) return std::nullopt;

    auto moves = base_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -100000;
    bgf::Move<char> best_move = moves[0];

    for (const auto& m : moves) {
        FourByFourBoard sim_board = *base_board;
        sim_board.update_board(m);
        int score = minimax(sim_board, max_depth - 1, -100000, 100000, false);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}


FourByFourConsoleUI::FourByFourConsoleUI() = default;

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [&](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<FourByFourMinimaxPlayer>(name, symbol, 5);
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

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int from_x, from_y, to_x, to_y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter from (row col) and to (row col): ";
    std::cin >> from_x >> from_y >> to_x >> to_y;
    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}
