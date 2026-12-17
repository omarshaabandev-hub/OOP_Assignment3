#pragma once

#include <array>
#include <memory>
#include <optional>
#include "BoardGame_Framework.h" // Your bgf header


class FourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;

};