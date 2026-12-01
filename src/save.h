#pragma once

#include <string>

#include "game.h"

// Where the game is saved:
// $XDG_DATA_HOME/rayjack/save.txt, or ~/.local/share/rayjack/save.txt
std::string savePath();

// Loads balance, bet and stats into a new game. False if there is no save yet.
bool loadGame(Game& game, const std::string& path);

// Saves balance, bet and stats, one "name value" per line
void saveGame(const Game& game, const std::string& path);
