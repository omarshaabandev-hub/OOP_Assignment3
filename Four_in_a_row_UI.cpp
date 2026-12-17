#include "Four_in_a_row_UI.h"
#include <limits>
#include <iostream>
#include"Four_in_a_row.h"
using namespace std;
FourConsoleUI::FourConsoleUI() :bgf::ConsoleUI<char>(3) {}
array<std::shared_ptr<bgf::Player<char>>, 2> FourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type= prompt_player_type(label);
        std::shared_ptr<bgf::Player<char>> p1;
        if (type==bgf::PlayerType::HUMAN) {
            p1= std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }

        else if (type==bgf::PlayerType::RANDOM) {
            p1= std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        else {
            p1 = std::make_shared<FourSmartPlayer>(name, symbol);
        }
        return p1;
    };
    return {create_player("Player X",'X'),create_player("Player O",'O')

    };
}
std::optional<bgf::Move<char>> FourConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int col;
    cout<<player.get_name()<<"("<<player.get_symbol()<<"), "<<"enter col(0 to 6)"<<endl;
    while (!(cin>>col) || col<0 || col>6) {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        cout<<"invalid choice,choose a number between 0 and 6"<<endl;
    }
    return bgf::Move<char> {0,col,player.get_symbol()};
}
