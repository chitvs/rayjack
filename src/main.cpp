#include <iostream>
#include <string>
using namespace std;

int main(){
    cout << "Would you like to start the game? [yes/no]" << endl;
    string answer;
    getline(cin, answer);
    if (answer == "yes") {

        cout << "game started! type exit to end the game." << endl;
        int roundNumber = 1;
        // Game game; // declare the game variable
        // game.initialize(); // initialize the game, shuffle deck, cards, players...
        // game.start(); // start the game
        // shuffle the deck

        while (answer != "exit"){
            cout << "This is round" << roundNumber << "." << endl;
            roundNumber++;

            bool bust = false;
            // card dealing order
            // player - house - player - house (flipped)
            Card playerCard1 = game.deck.getFirstCard();
            Card houseCard1 = game.deck.getFirstCard();
            Card playerCard2 = game.deck.getFirstCard();
            Card houseCard2 = game.deck.getFirstCard();

            int playerScore = playerCard1.getValue() + playerCard2.getValue();
            int houseScore = houseCard1.getValue() + houseCard2.getValue();

            cout << "Your cards are:" << playerCard1 << playerCard2 << endl;
            cout << "The house has:" << houseCard1 << endl;

            cout << "Hit or stand? [hit/stand]" << endl;

            while (getline(cin, answer) && answer == "hit") {
                Card playerCardX = game.deck.getFirstCard();
                playerScore += playerCardX.getValue();
                cout << "You got a " << playerCardX << endl;
                // bust check
                // todo: ace 1/11 logic, you should use hands
                if (playerScore > 21) {
                    bust = true;
                    cout << "You busted." << endl;
                    break;
                }
                cout << "Hit or stand? [hit/stand]" << endl;
            }

            while (houseScore < 17 && bust == false) {
                Card houseCardX = game.deck.getFirstCard();
                houseScore += houseCardX.getValue();
                if (houseScore > 21) {
                    bust = true;
                    cout << "The house busted." << endl;
                    break;
                }
            }

            if (bust == false) {
                cout << "The house scored: " << houseScore << " against your " << playerScore << endl;

                if (playerScore < houseScore) cout << "You lost." << endl;
                else if (playerScore != houseScore) cout << "You won!" << endl;
                else cout << "The game is a draw." << endl;
            }

            // if getFirstCard at any time returns -1
            // actually a better approach is to use the casino cut card.
            // the deck must be shuffled again (initialized)

            getline(cin, answer);
        }
        return 0;
    }
    else return 0;
}

/* raylib window stuff
 *
 #include "raylib.h"
int main(void)
{
    // width and height
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(60);

    // main game loop
    while (!WindowShouldClose()) // detect window close button or ESC key
    {
        // draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow(); // close window and OpenGL context

    return 0;
}
*/
