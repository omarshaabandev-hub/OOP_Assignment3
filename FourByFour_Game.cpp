#include "FourByFour_Game.h"

FourByFourBoard::FourByFourBoard(): bgf::Board<char>(4, 4, ' '){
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

    for (int i = 0; i < 4; ++i) {
        for (int start = 0; start <= 1; ++start) {
            if (board[i][start] == sym && board[i][start + 1] == sym && board[i][start + 2] == sym)
                return true;
            if (board[start][i] == sym && board[start + 1][i] == sym && board[start + 2][i] == sym)
                return true;
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym)
                return true;
        }
    }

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

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [&](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
            case bgf::PlayerType::AI:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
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

FourByFourConsoleUI::FourByFourConsoleUI() {
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int from_x, from_y, to_x, to_y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter from (row col) and to (row col): ";
    std::cin >> from_x >> from_y >> to_x >> to_y;
    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}


