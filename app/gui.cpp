#include <algorithm>
#include <string>

#include "raylib.h"

#if defined(__EMSCRIPTEN__)
#include <emscripten/html5.h>
#endif

#include "game.h"
#include "save.h"
#include "ui.h"

#if defined(__EMSCRIPTEN__)
// A phone screen has 2 or 3 pixels for each pixel of the page: the canvas gets them all,
// or the table is drawn small and blown up, blurry
void fitCanvas() {
    double width = 0;
    double height = 0;
    emscripten_get_element_css_size("#canvas", &width, &height);
    double ratio = emscripten_get_device_pixel_ratio();
    int w = static_cast<int>(width * ratio);
    int h = static_cast<int>(height * ratio);
    if (w > 0 && h > 0 && (w != GetScreenWidth() || h != GetScreenHeight())) {
        SetWindowSize(w, h);
    }
}
#endif

int main() {
#if defined(__EMSCRIPTEN__)
    // in the browser the page sets the size, see fitCanvas()
    SetConfigFlags(FLAG_MSAA_4X_HINT);
#else
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE); // smoother edges, resizable window
#endif
    InitWindow(screenWidth, screenHeight, "Blackjack");
#if defined(__EMSCRIPTEN__)
    // the page sets the pace, and there is nothing to quit
    SetExitKey(KEY_NULL);
#else
    SetWindowMinSize(screenWidth / 2, screenHeight / 2);
    SetTargetFPS(60);
    SetExitKey(KEY_Q);
#endif
    InitAudioDevice();
    initUi();

    // balance, bet and stats from the last game
    Game game;
    std::string path = savePath();
    Settings settings;
    loadGame(game, settings, path);
    setSettings(settings);
    int savedRound = game.getRound();

    // time since the dealer's last card, in seconds
    float dealerTimer = 0.0f;

    // the table is always screenWidth x screenHeight, scaled to fit the window
    Camera2D camera = {};

    // main game loop
    while (!WindowShouldClose()) {
#if defined(__EMSCRIPTEN__)
        fitCanvas();
#endif
        float scale = std::min(static_cast<float>(GetScreenWidth()) / screenWidth,
                               static_cast<float>(GetScreenHeight()) / screenHeight);
        camera.zoom = scale;
        camera.offset = Vector2{(GetScreenWidth() - screenWidth * scale) / 2,
                                (GetScreenHeight() - screenHeight * scale) / 2};

        // the mouse in table coordinates
        SetMouseOffset(-static_cast<int>(camera.offset.x), -static_cast<int>(camera.offset.y));
        SetMouseScale(1 / scale, 1 / scale);

        // input
        Action action = getAction(game);

        // update
        if (action == Action::deal) {
            game.startRound();
        } else if (action == Action::hit) {
            game.hit();
        } else if (action == Action::stand) {
            game.stand();
        } else if (action == Action::doubleDown) {
            game.doubleDown();
        } else if (action == Action::split) {
            game.split();
        } else if (action == Action::surrender) {
            game.surrender();
        } else if (action == Action::insure) {
            game.takeInsurance();
        } else if (action == Action::noInsure) {
            game.declineInsurance();
        } else if (action == Action::resetStats) {
            game.resetStats();
            saveGame(game, getSettings(), path);
        } else if (action == Action::betDown) {
            game.setBet(game.getBet() - minBet);
        } else if (action == Action::betUp) {
            game.setBet(game.getBet() + minBet);
        } else if (action == Action::betMin) {
            game.setBet(minBet);
        } else if (action == Action::betMax) {
            game.setBet(game.getBalance());
        }

        // dealer draws one card every getDealerDelay() seconds
        if (game.getState() == State::dealerTurn) {
            dealerTimer += GetFrameTime();
            if (dealerTimer >= getDealerDelay()) {
                dealerTimer = 0.0f;
                game.dealerStep();
            }
        } else {
            dealerTimer = 0.0f;
        }

        // save when a setting changes
        Settings now = getSettings();
        if (now.speed != settings.speed || now.sound != settings.sound) {
            settings = now;
            saveGame(game, settings, path);
        }

        // save after every round
        if (game.getState() == State::finished && game.getRound() != savedRound) {
            saveGame(game, getSettings(), path);
            savedRound = game.getRound();
        }

        // draw
        BeginDrawing();
        BeginMode2D(camera);
        drawTable(game);
        EndMode2D();
        EndDrawing();
    }

    saveGame(game, getSettings(), path);
    closeUi();
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
