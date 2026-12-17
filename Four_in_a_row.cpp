#include "Four_in_a_row.h"
Four_in_a_row::Four_in_a_row()
    : bgf::Board<char>(6, 7, BLANK) {}
bool Four_in_a_row::update_board(const bgf::Move<char>& move) {
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(0, y) || board[0][y] != BLANK || (sym !='X' && sym !='O')) {
        return false;
    }
    for (int i=rows-1 ;i>=0;i--) {
    if (board[i][y] == BLANK) {
        board[i][y] = sym;
        n_moves++;

        return true;
    }

    }
    return false;
}
bool Four_in_a_row::has_four(char s) const {
    for (int i=0;i<rows;i++) {
        for (int j=0;j<columns;j++) {
            if ((in_bounds(i+3, j)&& s==board[i+3][j] && s==board[i+2][j]&& s==board[i+1][j]&& s==board[i][j]) || (in_bounds(i, j+3) && s==board[i][j+3]&& s==board[i][j+2]&& s==board[i][j+1]&& s==board[i][j]) || (in_bounds(i+3, j+3)&& s==board[i+3][j+3]&& s==board[i+2][j+2]&& s==board[i+1][j+1]&&  s==board[i][j]) || (in_bounds(i+3, j-3)&& s==board[i+3][j-3]&& s==board[i+2][j-2]&& s==board[i+1][j-1]&& s==board[i][j]) ) {
                return true;
            }
        }
    }
    return false;
}
bool Four_in_a_row::is_win(const bgf::Player<char> &player) const {
    return has_four(player.get_symbol());
}

bool Four_in_a_row::is_draw(const bgf::Player<char> &player) const {
    return n_moves == rows*columns && !is_win(player);
}
std::vector<bgf::Move<char>> Four_in_a_row::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(42 - n_moves);


        for (int j = 0; j < columns; ++j) {
            if (board[0][j] == BLANK) {
                moves.emplace_back(0, j, symbol);
            }
        }
    return moves;
}
std::unique_ptr<bgf::Board<char>> Four_in_a_row::clone() const {
    return std::make_unique<Four_in_a_row>(*this);
}
bool Four_in_a_row::undo_move(const bgf::Move<char>& move) {
    int y = move.get_y();
    if (!in_bounds(0, y)) {
        return false;
    }
   for (int i=0;i<rows;i++) {
if (board[i][y] != BLANK) {
    board[i][y] = BLANK;
    n_moves--;
    return true;
}
   }
return false;
}
FourSmartPlayer::FourSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

bool FourSmartPlayer::wins_with(bgf::Board<char>& b,
                                const bgf::Move<char>& m, char s) const {
    if (!b.update_board(m)) return false;
    bgf::Player<char> probe("probe", s, bgf::PlayerType::AI);
    bool win = b.is_win(probe);
    b.undo_move(m);
    return win;
}

std::optional<bgf::Move<char>> FourSmartPlayer::choose_move() {
    const bgf::Board<char>* real = this->get_board_ptr();
    if (!real) return std::nullopt;

    auto sim = real->clone();
    if (!sim) return std::nullopt;

    char me  = this->symbol;
    char opp = (me == 'X') ? 'O' : 'X';

    auto moves = sim->get_valid_moves(me);
    if (moves.empty()) return std::nullopt;

    for (auto& m : moves)
        if (wins_with(*sim, m, me)) return m;

    for (auto& m : moves) {
        bgf::Move<char> theirs(0, m.get_y(), opp);
        if (wins_with(*sim, theirs, opp)) return m;
    }

    int order[7] = {3, 2, 4, 1, 5, 0, 6};
    for (int col : order) {
        for (auto& m : moves) {
            if (m.get_y() != col) continue;

            sim->update_board(m);
            bgf::Move<char> theirs(0, col, opp);
            bool gives_win = wins_with(*sim, theirs, opp);
            sim->undo_move(m);

            if (!gives_win) return m;
        }
    }

    return moves[0];
}