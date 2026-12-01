#pragma once

#include <string>

#include "game.h"

// Where the game is saved:
// $XDG_DATA_HOME/rayjack/save.txt, or ~/.local/share/rayjack/save.txt
std::string savePath();

// speed is the speed setting of the window version (0 slow, 1 normal, 2 fast),
// saved with the game so it stays the same next time

// Loads balance, bet, stats and speed into a new game. False if there is no save yet.
bool loadGame(Game& game, int& speed, const std::string& path);

// Saves balance, bet, stats and speed, one "name value" per line
void saveGame(const Game& game, int speed, const std::string& path);
