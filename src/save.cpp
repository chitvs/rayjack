#include "save.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>

std::string savePath() {
    const char* data = std::getenv("XDG_DATA_HOME");
    const char* home = std::getenv("HOME");

    std::string dir = ".";
    if (data != nullptr && *data != '\0') {
        dir = data;
    } else if (home != nullptr && *home != '\0') {
        dir = std::string(home) + "/.local/share";
    }
    return dir + "/rayjack/save.txt";
}

bool loadGame(Game& game, int& speed, const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        return false;
    }

    int balance = startBalance;
    int bet = minBet;
    Stats stats;

    std::string name;
    int value;
    while (in >> name >> value) {
        if (name == "balance") {
            balance = value;
        } else if (name == "bet") {
            bet = value;
        } else if (name == "hands") {
            stats.hands = value;
        } else if (name == "won") {
            stats.won = value;
        } else if (name == "lost") {
            stats.lost = value;
        } else if (name == "pushed") {
            stats.pushed = value;
        } else if (name == "blackjacks") {
            stats.blackjacks = value;
        } else if (name == "best") {
            stats.best = value;
        } else if (name == "speed") {
            speed = value;
        }
    }

    game.restore(balance, bet, stats);
    return true;
}

void saveGame(const Game& game, int speed, const std::string& path) {
    std::error_code error;
    std::filesystem::create_directories(std::filesystem::path(path).parent_path(), error);

    std::ofstream out(path);
    const Stats& stats = game.getStats();
    out << "balance " << game.getBankroll() << "\n"
        << "bet " << game.getBet() << "\n"
        << "hands " << stats.hands << "\n"
        << "won " << stats.won << "\n"
        << "lost " << stats.lost << "\n"
        << "pushed " << stats.pushed << "\n"
        << "blackjacks " << stats.blackjacks << "\n"
        << "best " << stats.best << "\n"
        << "speed " << speed << "\n";
}
