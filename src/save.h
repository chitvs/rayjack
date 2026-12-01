#pragma once

#include <string>

#include "game.h"

// Where the game is saved:
// $XDG_DATA_HOME/rayjack/save.txt, or ~/.local/share/rayjack/save.txt
std::string savePath();

// The settings of the window version, saved with the game so they stay the same next time
struct Settings {
    int speed = 1;      // 0 slow, 1 normal, 2 fast
    bool sound = true;
};

// Loads balance, bet, stats and settings into a new game. False if there is no save yet.
bool loadGame(Game& game, Settings& settings, const std::string& path);

// Saves balance, bet, stats and settings, one "name value" per line
void saveGame(const Game& game, const Settings& settings, const std::string& path);
