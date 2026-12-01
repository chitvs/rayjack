#include "faces.h"

// Pixel art portraits, 14 x 24. Each letter is a color:
//   .  nothing         Y  gold          S  skin
//   R  robe            B  robe accent   H  hair
//   K  black           G  grey beard
const int faceW = 14;
const int faceH = 24;

const char* king[faceH] = {
    "..Y...YY...Y..",
    "..YY..YY..YY..",
    "..YYYYYYYYYY..",
    "..YBYYRRYYBY..",
    "..YYYYYYYYYY..",
    "..HSSSSSSSSH..",
    "..HSKKSSKKSH..",
    "..HSSSSSSSSH..",
    "..HSSSSSSSSH..",
    "..HGSSKKSSGH..",
    "...GGGGGGGG...",
    "....GGGGGG....",
    ".....GGGG.....",
    "..YYYYYYYYYY..",
    ".RRRRRYYRRRRR.",
    "RRRRRRYYRRRRRR",
    "RRBRRRYYRRRBRR",
    "RRRRRRYYRRRRRR",
    "..YYYYYYYYYY..",
    "..RRRRYYRRRR..",
    "..BRRRYYRRRB..",
    "..RRRRYYRRRR..",
    "..RRRRYYRRRR..",
    "..RRRRYYRRRR..",
};

const char* queen[faceH] = {
    "......YY......",
    ".....YRRY.....",
    "....YYYYYY....",
    "...HHHHHHHH...",
    "..HHSSSSSSHH..",
    "..HSSSSSSSSH..",
    "..HSKKSSKKSH..",
    "..HSSSSSSSSH..",
    "..HSSSSSSSSH..",
    "..HSSSRRSSSH..",
    "..HHSSSSSSHH..",
    "..HHHSSSSHHH..",
    "..HHHHSSHHHH..",
    ".HHHYYYYYYHHH.",
    ".RRRRRYYRRRRR.",
    "RRRRRRRRRRRRRR",
    "RRBRRRRRRRRBRR",
    "RRRRRRRRRRRRRR",
    "..YYYYYYYYYY..",
    "..RRRRRRRRRR..",
    "..RBRRRRRRBR..",
    "..RRRRRRRRRR..",
    "..BRRRRRRRRB..",
    "..RRRRRRRRRR..",
};

const char* jack[faceH] = {
    "..........YY..",
    ".........YY...",
    "...BBBBBBYB...",
    "..BBBBBBBBBB..",
    ".BBBBBBBBBBBB.",
    "..HSSSSSSSSH..",
    "..HSKKSSKKSH..",
    "..HSSSSSSSSH..",
    "..HSSSSSSSSH..",
    "..HSSSKKSSSH..",
    "...SSSSSSSS...",
    "....SSSSSS....",
    ".....SSSS.....",
    "..YYYYYYYYYY..",
    ".RRRRRRRRRRRR.",
    "RRRRRRRRRRRRRR",
    "RRBRRRYYRRRBRR",
    "RRRRRRRRRRRRRR",
    "..KKKKYYKKKK..",
    "..RRRRRRRRRR..",
    "..RRRRYYRRRR..",
    "..RRRRRRRRRR..",
    "..RRRRRRRRRR..",
    "..RRRRRRRRRR..",
};

const Color red   = {178, 28, 38, 255};
const Color navy  = {38, 52, 110, 255};
const Color gold  = {212, 175, 55, 255};
const Color skin  = {240, 196, 150, 255};
const Color hair  = {110, 62, 30, 255};
const Color black = {25, 25, 30, 255};
const Color grey  = {150, 150, 150, 255};

void drawFace(Rank rank, bool redSuit, float cx, float cy, float pixel) {
    const char** face = (rank == Rank::King) ? king : (rank == Rank::Queen) ? queen : jack;
    Color robe = redSuit ? red : navy;
    Color accent = redSuit ? navy : red;

    float x0 = cx - faceW * pixel / 2.0f;
    float y0 = cy - faceH * pixel / 2.0f;

    for (int row = 0; row < faceH; row++) {
        for (int col = 0; col < faceW; col++) {
            Color color;
            switch (face[row][col]) {
                case 'Y': color = gold;   break;
                case 'S': color = skin;   break;
                case 'R': color = robe;   break;
                case 'B': color = accent; break;
                case 'H': color = hair;   break;
                case 'K': color = black;  break;
                case 'G': color = grey;   break;
                default:  continue;
            }
            DrawRectangleV(Vector2{x0 + col * pixel, y0 + row * pixel}, Vector2{pixel, pixel}, color);
        }
    }
}
