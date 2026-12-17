#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include <iostream>

#include "Four_in_a_row.h"
#include "Four_in_a_row_UI.h"
#include "Memory_UI.h"
#include "Memory_Board.h"
#include "Sus_Game_UI.h"
#include "Sus_Game.h"
#include "Numerical_Game.h"
#include "Misere_Game.h"
#include "Infinity_Game.h"
#include "Pyramid_Game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Tic_Tac_Toe.h"

using namespace std;

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_SUS() {
    auto ui = std::make_shared<SusConsoleUI>();
    auto board = std::make_shared<SusBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Four_in_a_row() {
    auto ui = std::make_shared<FourConsoleUI>();
    auto board= std::make_shared<Four_in_a_row>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fourbyfour() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fivebyfive() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    try {
        auto ui = std::make_shared<WordConsoleUI>();
        auto board = std::make_shared<WordBoard>();
        auto players = ui->setup_players();
        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    }
    catch (const std::exception& e) {
        std::cout << e.what() << "\n";
    }
}
int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            <<"2. Memory Tic-Tac-Toe"<<endl
            << "3. Numerical Tic-Tac-Toe\n"
            << "4. SUS\n"
            << "5. Four-in-a-row\n"
            << "6. Misere Tic-Tac-Toe\n"
            << "7. Infinity Tic-Tac-Toe\n"
            << "8. Pyramid Tic-Tac-Toe\n"
            << "9. Diamond Tic-Tac-Toe\n"
            << "10. 4x4 Tic-Tac-Toe\n"
            << "11. 5x5 Tic-Tac-Toe\n"
            << "12. Word Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
                case 1:
                play_xo();
                break;
                case 2:
                play_memory();
                break;
                case 3:
                play_numerical();
                break;
                case 4:
                play_SUS();
                break;
                case 5:
                play_Four_in_a_row();
                break;
                case 6:
                play_misere();
                break;
                case 7:
                play_infinity();
                break;
                case 8:
                play_pyramid();
                break;
                case 9:
                play_diamond();
                break;
                case 10:
                play_fourbyfour();
                break;
            case 11:
                play_fivebyfive();
                break;
            case 12:
                play_word();
                break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}