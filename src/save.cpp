#include "save.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

#if defined(__EMSCRIPTEN__)
#include <emscripten.h>

// In the browser files are lost when the page closes: the save goes in localStorage.
// The text has only letters, digits, spaces and new lines, so it fits in a JavaScript string.
void webSave(const std::string& text) {
    std::string escaped;
    for (char c : text) {
        escaped += (c == '\n') ? std::string("\\n") : std::string(1, c);
    }
    std::string script = "try { localStorage.setItem('rayjack', '" + escaped + "'); } catch (e) {}";
    emscripten_run_script(script.c_str());
}

std::string webLoad() {
    return emscripten_run_script_string(
        "(function () { try { return localStorage.getItem('rayjack') || ''; } catch (e) { return ''; } })()");
}
#endif

std::string savePath() {
    const char* data = std::getenv("XDG_DATA_HOME");
    const char* home = std::getenv("HOME");

    std::string dir = ".";
    if (data != nullptr && *data != '\0') {
        dir = data;
    } else if (home != nullptr && *home != '\0') {
        dir = std::string(home) + "/.local/share";
    }
#if defined(_WIN32)
    // on Windows HOME is usually not set: the save goes in %APPDATA%\rayjack
    const char* appData = std::getenv("APPDATA");
    if ((data == nullptr || *data == '\0') && appData != nullptr && *appData != '\0') {
        dir = appData;
    }
#endif
    return dir + "/rayjack/save.txt";
}

// the saved text, from the file or from the browser; false if there is none
bool readSave(const std::string& path, std::string& text) {
#if defined(__EMSCRIPTEN__)
    (void)path;
    text = webLoad();
    return !text.empty();
#else
    std::ifstream in(path);
    if (!in) {
        return false;
    }
    std::stringstream buffer;
    buffer << in.rdbuf();
    text = buffer.str();
    return true;
#endif
}

void writeSave(const std::string& path, const std::string& text) {
#if defined(__EMSCRIPTEN__)
    (void)path;
    webSave(text);
#else
    std::error_code error;
    std::filesystem::create_directories(std::filesystem::path(path).parent_path(), error);
    std::ofstream out(path);
    out << text;
#endif
}

bool loadGame(Game& game, Settings& settings, const std::string& path) {
    std::string text;
    if (!readSave(path, text)) {
        return false;
    }

    int balance = startBalance;
    int bet = minBet;
    Stats stats;

    std::istringstream in(text);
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
            settings.speed = value;
        } else if (name == "sound") {
            settings.sound = (value != 0);
        }
    }

    game.restore(balance, bet, stats);
    return true;
}

void saveGame(const Game& game, const Settings& settings, const std::string& path) {
    const Stats& stats = game.getStats();
    std::ostringstream out;
    out << "balance " << game.getBankroll() << "\n"
        << "bet " << game.getBet() << "\n"
        << "hands " << stats.hands << "\n"
        << "won " << stats.won << "\n"
        << "lost " << stats.lost << "\n"
        << "pushed " << stats.pushed << "\n"
        << "blackjacks " << stats.blackjacks << "\n"
        << "best " << stats.best << "\n"
        << "speed " << settings.speed << "\n"
        << "sound " << settings.sound << "\n";
    writeSave(path, out.str());
}
