#include <string>
#include <vector>

#include "raylib.h"

#include "game.h"

const int screenWidth = 800;
const int screenHeight = 450;

std::string outcomeToString(Outcome o) {
    switch (o) {
        case Outcome::playerBlackjack: return "Blackjack! You won!";
        case Outcome::playerWin:       return "You won!";
        case Outcome::dealerWin:       return "You lost.";
        case Outcome::playerBust:      return "You busted.";
        case Outcome::dealerBust:      return "The house busted. You won!";
        case Outcome::push:            return "The game is a draw.";
        case Outcome::none:            return "";
    }
    return "?";
}

// one card per line, the second one can be hidden
void drawHand(const Hand& hand, int x, int y, bool hideSecond) {
    const std::vector<Card>& cards = hand.getCards();
    for (size_t i = 0; i < cards.size(); i++) {
        std::string text = (hideSecond && i == 1) ? "??" : cards[i].toString();
        DrawText(text.c_str(), x, y + 30 * static_cast<int>(i), 20, WHITE);
    }
}

int main() {
    InitWindow(screenWidth, screenHeight, "Blackjack");
    SetTargetFPS(60);

    Game game;

    // main game loop
    while (!WindowShouldClose()) {
        // input
        if (IsKeyPressed(KEY_N)) {
            game.startRound();
        }
        if (IsKeyPressed(KEY_H)) {
            game.hit();
        }
        if (IsKeyPressed(KEY_S)) {
            game.stand();
        }

        // the dealer plays all at once
        while (game.getState() == State::dealerTurn) {
            game.dealerStep();
        }

        // draw
        State state = game.getState();
        const Hand& dealer = game.getDealer();
        const Hand& player = game.getPlayer();
        bool hide = (state == State::playerTurn);

        BeginDrawing();
        ClearBackground(DARKGREEN);

        std::string dealerLabel = "DEALER";
        if (!hide && !dealer.getCards().empty()) {
            dealerLabel += "  " + std::to_string(dealer.value());
        }
        DrawText(dealerLabel.c_str(), 50, 40, 24, YELLOW);
        drawHand(dealer, 50, 80, hide);

        std::string playerLabel = "YOU";
        if (!player.getCards().empty()) {
            playerLabel += "  " + std::to_string(player.value());
        }
        DrawText(playerLabel.c_str(), 420, 40, 24, YELLOW);
        drawHand(player, 420, 80, false);

        std::string message;
        if (state == State::ready) {
            message = "Press N to deal";
        } else if (state == State::playerTurn) {
            message = "H = hit    S = stand";
        } else {
            message = outcomeToString(game.getOutcome()) + "    N = new round";
        }
        DrawText(message.c_str(), 50, 380, 24, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
