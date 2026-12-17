#include "Sus_Game_UI.h"
#include <iostream>
#include <limits>
#include "Sus_Game.h"
using namespace std;
 SusConsoleUI::SusConsoleUI() :bgf::ConsoleUI<char>(3) {}
array<std::shared_ptr<bgf::Player<char>>, 2> SusConsoleUI::setup_players() {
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
             p1 = std::make_shared<SusMinimaxPlayer>(name, symbol);
         }
         return p1;
     };
     return {create_player("Player S",'S'),create_player("Player U",'U')

     };
 }
std::optional<bgf::Move<char>> SusConsoleUI::get_human_move(const bgf::Player<char> &player) {
     int row;
     int col;
     cout<<player.get_name()<<"("<<player.get_symbol()<<"), "<<"enter row and col(0 to 2)"<<endl;
     while (!(cin>>row>>col) || row<0 || col<0 || row>2 || col>2) {
         cin.clear();
         cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

         cout<<"invalid choice,choose a number between 0 and 2"<<endl;
     }
     return bgf::Move<char> {row,col,player.get_symbol()};
 }
