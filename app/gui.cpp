#include "raylib.h"

#include "game.h"
#include "ui.h"

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT); // smoother circles and edges
    InitWindow(screenWidth, screenHeight, "Blackjack");
    SetTargetFPS(60);
    SetExitKey(KEY_Q);
    initUi();

    Game game;

    // time between dealer cards, in seconds
    const float dealerDelay = 0.6f;
    float dealerTimer = 0.0f;

    // main game loop
    while (!WindowShouldClose()) {
        // input
        Action action = getAction(game);

        // update
        if (action == Action::deal) {
            game.startRound();
        } else if (action == Action::hit) {
            game.hit();
        } else if (action == Action::stand) {
            game.stand();
        }

        // dealer draws one card every dealerDelay seconds
        if (game.getState() == State::dealerTurn) {
            dealerTimer += GetFrameTime();
            if (dealerTimer >= dealerDelay) {
                dealerTimer = 0.0f;
                game.dealerStep();
            }
        } else {
            dealerTimer = 0.0f;
        }

        // draw
        BeginDrawing();
        drawTable(game);
        EndDrawing();
    }

    closeUi();
    CloseWindow();

    return 0;
}
