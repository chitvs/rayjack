#pragma once

#include "game.h"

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
    betDown,
    betUp
};

// Call after InitWindow / before CloseWindow
void initUi();
void closeUi();

// Reads keyboard and mouse for this frame
Action getAction(const Game& game);

// Draws the whole table
void drawTable(const Game& game);
