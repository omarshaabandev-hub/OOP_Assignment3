#include "BoardGame_Framework.h"
#include "FiveByFive_Game.h"
#include "XO_Game.h"
#include "Word_Tic_Tac_Toe.h"

#include <QApplication>
#include <QComboBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include <array>
#include <memory>
#include <vector>

class GameWindow final : public QMainWindow {
    enum class GameKind { ClassicXO, FiveByFive, WordTicTacToe };

public:
    GameWindow() {
        setWindowTitle("FCAI Board Games");
        resize(620, 790);
        setStyleSheet(
            "QMainWindow, QWidget { background-color: #d8f0eb; }"
            "QLabel { color: #173f50; }"
            "QGroupBox { color: #155b58; font-weight: 700; border: 1px solid #91c9ba;"
            " border-radius: 10px; margin-top: 10px; padding: 10px; background: #c8e7df; }"
            "QPushButton { border: 1px solid #85c3b0; border-radius: 12px; padding: 12px;"
            " background: #c2e8d8; color: #174c55; font-size: 16px; }"
            "QPushButton:hover { background: #a9dcc9; }"
            "QComboBox, QLineEdit { background: #f1faf7; color: #102f46; padding: 8px;"
            " border: 1px solid #87bdb2; border-radius: 8px; }"
            "QComboBox QAbstractItemView { background: #f1faf7; color: #102f46;"
            " selection-background-color: #8fcbb6; selection-color: #102f46; }");
        showMenu();
    }

private:
    std::shared_ptr<bgf::Board<char>> board_;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players_;
    std::unique_ptr<bgf::GameEngine<char>> game_;
    std::vector<QPushButton*> cells_;
    QLabel* status_ = nullptr;
    QLabel* score_ = nullptr;
    QLineEdit* nameXInput_ = nullptr;
    QLineEdit* nameOInput_ = nullptr;
    QComboBox* typeXInput_ = nullptr;
    QComboBox* typeOInput_ = nullptr;
    QString playerXName_ = "Player X";
    QString playerOName_ = "Player O";
    bool playerXIsAI_ = false;
    bool playerOIsAI_ = false;
    int size_ = 3;
    GameKind gameKind_ = GameKind::ClassicXO;

    void setPage(QWidget* page) {
        QWidget* old = takeCentralWidget();
        setCentralWidget(page);
        if (old) old->deleteLater();
    }

    QLabel* heading(const QString& text, int size) {
        auto* label = new QLabel(text);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet(QString("font-size: %1px; font-weight: 700;").arg(size));
        return label;
    }

    void showMenu() {
        auto* page = new QWidget;
        auto* layout = new QVBoxLayout(page);
        layout->setContentsMargins(36, 24, 36, 24);
        layout->setSpacing(12);
        layout->addStretch();
        layout->addWidget(heading("FCAI Board Games", 30));
        layout->addWidget(heading("Choose a game and set up the players", 15));

        auto* playersGroup = new QGroupBox("Players");
        auto* playersGrid = new QGridLayout(playersGroup);
        playersGrid->addWidget(new QLabel("Player"), 0, 0);
        playersGrid->addWidget(new QLabel("Name"), 0, 1);
        playersGrid->addWidget(new QLabel("Type"), 0, 2);

        nameXInput_ = new QLineEdit(playerXName_);
        nameXInput_->setPlaceholderText("Player X name");
        typeXInput_ = new QComboBox;
        typeXInput_->addItems({"Human", "Smart AI"});
        typeXInput_->setCurrentIndex(playerXIsAI_ ? 1 : 0);
        playersGrid->addWidget(new QLabel("X / Player 1"), 1, 0);
        playersGrid->addWidget(nameXInput_, 1, 1);
        playersGrid->addWidget(typeXInput_, 1, 2);

        nameOInput_ = new QLineEdit(playerOName_);
        nameOInput_->setPlaceholderText("Player O name");
        typeOInput_ = new QComboBox;
        typeOInput_->addItems({"Human", "Smart AI"});
        typeOInput_->setCurrentIndex(playerOIsAI_ ? 1 : 0);
        playersGrid->addWidget(new QLabel("O / Player 2"), 2, 0);
        playersGrid->addWidget(nameOInput_, 2, 1);
        playersGrid->addWidget(typeOInput_, 2, 2);
        layout->addWidget(playersGroup);

        auto* classic = new QPushButton("Classic X-O  ·  3 × 3");
        auto* five = new QPushButton("Five-by-Five Tic-Tac-Toe");
        auto* word = new QPushButton("Word Tic-Tac-Toe");
        auto* exit = new QPushButton("Exit");
        layout->addWidget(classic);
        layout->addWidget(five);
        layout->addWidget(word);
        layout->addWidget(exit);
        layout->addStretch();

        connect(classic, &QPushButton::clicked, this, [this] {
            savePlayerSettings();
            startGame(GameKind::ClassicXO);
        });
        connect(five, &QPushButton::clicked, this, [this] {
            savePlayerSettings();
            startGame(GameKind::FiveByFive);
        });
        connect(word, &QPushButton::clicked, this, [this] {
            savePlayerSettings();
            startGame(GameKind::WordTicTacToe);
        });
        connect(exit, &QPushButton::clicked, this, &QWidget::close);
        setPage(page);
    }

    void savePlayerSettings() {
        const QString enteredX = nameXInput_->text().trimmed();
        const QString enteredO = nameOInput_->text().trimmed();
        playerXName_ = enteredX.isEmpty() ? "Player X" : enteredX;
        playerOName_ = enteredO.isEmpty() ? "Player O" : enteredO;
        playerXIsAI_ = typeXInput_->currentIndex() == 1;
        playerOIsAI_ = typeOInput_->currentIndex() == 1;
    }

    std::shared_ptr<bgf::Player<char>> makePlayer(
        const QString& name, char symbol, bool smartAI) const {
        const std::string playerName = name.toStdString();
        if (!smartAI)
            return std::make_shared<bgf::Player<char>>(
                playerName, symbol, bgf::PlayerType::HUMAN);
        const bool aiVsAi = playerXIsAI_ && playerOIsAI_;
        if (gameKind_ == GameKind::WordTicTacToe)
            return std::make_shared<WordSmartAI>(playerName, symbol, aiVsAi);
        if (gameKind_ == GameKind::ClassicXO)
            return std::make_shared<XOMinimaxPlayer>(playerName, symbol, aiVsAi);
        return std::make_shared<FiveByFiveAI>(playerName, symbol, aiVsAi);
    }

    void startGame(GameKind kind) {
        gameKind_ = kind;
        size_ = kind == GameKind::FiveByFive ? 5 : 3;
        if (kind == GameKind::ClassicXO) {
            board_ = std::make_shared<XOBoard>();
            players_[0] = makePlayer(playerXName_, 'X', playerXIsAI_);
            players_[1] = makePlayer(playerOName_, 'O', playerOIsAI_);
        } else if (kind == GameKind::FiveByFive) {
            board_ = std::make_shared<FiveByFiveBoard>();
            players_[0] = makePlayer(playerXName_, 'X', playerXIsAI_);
            players_[1] = makePlayer(playerOName_, 'O', playerOIsAI_);
        } else {
            board_ = std::make_shared<WordBoard>();
            players_[0] = makePlayer(playerXName_, '1', playerXIsAI_);
            players_[1] = makePlayer(playerOName_, '2', playerOIsAI_);
        }
        game_ = std::make_unique<bgf::GameEngine<char>>(board_, players_);

        auto* page = new QWidget;
        auto* layout = new QVBoxLayout(page);
        layout->setContentsMargins(28, 24, 28, 24);
        layout->setSpacing(14);

        const QString gameTitle = kind == GameKind::ClassicXO
            ? "Classic X-O"
            : kind == GameKind::FiveByFive
                ? "Five-by-Five Tic-Tac-Toe"
                : "Word Tic-Tac-Toe";
        layout->addWidget(heading(gameTitle, 24));
        status_ = heading("", 17);
        score_ = heading("", 14);
        layout->addWidget(status_);
        layout->addWidget(score_);
        if (kind == GameKind::WordTicTacToe)
            score_->setText("Enter one letter each turn. Make a valid 3-letter word in a line.");

        auto* grid = new QGridLayout;
        grid->setSpacing(7);
        cells_.clear();
        for (int row = 0; row < size_; ++row) {
            for (int col = 0; col < size_; ++col) {
                auto* cell = new QPushButton;
                cell->setMinimumSize(size_ == 3 ? 112 : 70, size_ == 3 ? 112 : 70);
                cell->setStyleSheet("QPushButton { font-size: 34px; font-weight: 700;"
                                    " color: #173f50; border: 2px solid #79b9ae;"
                                    " border-radius: 10px; background: #c2e8d8; }");
                grid->addWidget(cell, row, col);
                cells_.push_back(cell);
                connect(cell, &QPushButton::clicked, this, [this, row, col] {
                    makeMove(row, col);
                });
            }
        }
        layout->addLayout(grid, 1);

        auto* buttons = new QHBoxLayout;
        auto* restart = new QPushButton("New game");
        auto* back = new QPushButton("Main menu");
        buttons->addWidget(restart);
        buttons->addWidget(back);
        layout->addLayout(buttons);
        connect(restart, &QPushButton::clicked, this, [this] {
            startGame(gameKind_);
        });
        connect(back, &QPushButton::clicked, this, [this] {
            game_.reset();
            board_.reset();
            showMenu();
        });

        setPage(page);
        refreshBoard();
        runComputerTurns();
    }

    void makeMove(int row, int col) {
        if (!game_ || game_->get_status() != bgf::GameStatus::IN_PROGRESS)
            return;
        const auto& player = game_->get_current_player();
        if (player.get_type() != bgf::PlayerType::HUMAN)
            return;

        char moveSymbol = player.get_symbol();
        if (gameKind_ == GameKind::WordTicTacToe) {
            bool accepted = false;
            const QString letter = QInputDialog::getText(
                this, "Choose a letter",
                QString::fromStdString(player.get_name()) + ": enter one letter (A-Z)",
                QLineEdit::Normal, QString(), &accepted).trimmed().toUpper();
            if (!accepted) return;
            if (letter.size() != 1 || letter[0] < QChar('A') || letter[0] > QChar('Z')) {
                QMessageBox::information(this, "Invalid letter", "Please enter one letter from A to Z.");
                return;
            }
            moveSymbol = letter[0].toLatin1();
        }

        if (!game_->submit_move(bgf::Move<char>(row, col, moveSymbol)))
            return;
        refreshBoard();
        runComputerTurns();
    }

    void runComputerTurns() {
        while (game_ && game_->get_status() == bgf::GameStatus::IN_PROGRESS &&
               game_->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            const auto& computer = game_->get_current_player();
            status_->setText(QString::fromStdString(
                computer.get_name() + " (" + computer.get_symbol() + ") is thinking..."));
            QApplication::processEvents();
            if (!game_->step_ai())
                break;
            refreshBoard();
        }
    }

    void refreshBoard() {
        if (!game_) return;
        const auto matrix = game_->get_board().get_display_matrix();
        for (int row = 0; row < size_; ++row) {
            for (int col = 0; col < size_; ++col) {
                const char mark = matrix[row][col];
                auto* cell = cells_[static_cast<std::size_t>(row * size_ + col)];
                cell->setText(mark == ' ' ? QString() : QString(QChar(mark)));
                const bool humanTurn = game_->get_status() == bgf::GameStatus::IN_PROGRESS &&
                    game_->get_current_player().get_type() == bgf::PlayerType::HUMAN;
                cell->setEnabled(mark == ' ' && humanTurn);
                cell->setStyleSheet(mark == 'X'
                    ? "QPushButton { font-size: 34px; font-weight: 700; color: #176fb1;"
                      " border: 2px solid #79b9ae; border-radius: 10px; background: #c2e8d8; }"
                    : mark == 'O'
                    ? "QPushButton { font-size: 34px; font-weight: 700; color: #087b62;"
                      " border: 2px solid #79b9ae; border-radius: 10px; background: #c2e8d8; }"
                    : "QPushButton { font-size: 34px; font-weight: 700; color: #173f50;"
                      " border: 2px solid #79b9ae; border-radius: 10px; background: #c2e8d8; }");
            }
        }

        if (game_->get_status() != bgf::GameStatus::IN_PROGRESS) {
            QString result = QString::fromStdString(game_->get_status_message());
            if (gameKind_ == GameKind::WordTicTacToe) {
                const auto* wordBoard = dynamic_cast<const WordBoard*>(&game_->get_board());
                if (wordBoard) {
                    const std::string word = wordBoard->get_winning_word();
                    if (!word.empty())
                        result += "  Winning word: " + QString::fromStdString(word);
                }
            }
            status_->setText(result);
        } else {
            const auto& current = game_->get_current_player();
            status_->setText(QString::fromStdString(
                "Turn: " + current.get_name() + " (" + current.get_symbol() + ")"));
        }

        if (gameKind_ == GameKind::FiveByFive) {
            const auto* fiveBoard = dynamic_cast<const FiveByFiveBoard*>(&game_->get_board());
            score_->setText(QString("Sequences — %1: %2   %3: %4")
                .arg(QString::fromStdString(players_[0]->get_name()))
                .arg(fiveBoard->count_sequences('X'))
                .arg(QString::fromStdString(players_[1]->get_name()))
                .arg(fiveBoard->count_sequences('O')));
        } else if (gameKind_ != GameKind::WordTicTacToe) {
            score_->clear();
        }
    }
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    GameWindow window;
    window.show();
    return app.exec();
}
