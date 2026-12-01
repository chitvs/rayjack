#pragma once

#include "raylib.h"

#include "card.h"

// Pixel art portrait of a J, Q or K, centered on (cx, cy).
// pixel is the size of one square of the drawing.
void drawFace(Rank rank, bool redSuit, float cx, float cy, float pixel);
