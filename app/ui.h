#pragma once

#include "game.h"
#include "save.h"

// Window size
const int screenWidth = 1024;
const int screenHeight = 720;

// What the player asked for in this frame
enum class Action {
    none,
    deal,
    hit,
    stand,
    doubleDown,
    split,
    surrender,
    insure,
    noInsure,
    resetStats,
    betDown,
    betUp,
    betMin,
    betMax
};

// Call after InitWindow / before CloseWindow
void initUi();
void closeUi();

// Seconds between the dealer's cards, chosen in the rules panel
float getDealerDelay();

// Dealer speed and sound, changed in the game and saved with it
Settings getSettings();
void setSettings(const Settings& settings);

// Reads keyboard and mouse for this frame
Action getAction(const Game& game);

// Draws the whole table
void drawTable(const Game& game);
