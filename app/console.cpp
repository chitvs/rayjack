#include <iostream>
#include <string>

#include "game.h"

using namespace std;

void printHand(const Hand& hand) {
    for (const Card& c : hand.getCards()) {
        cout << "  " << c.toString() << endl;
    }
    cout << "  " << "Total: " << hand.value() << endl;
}

string outcomeToString(Outcome o) {
    switch (o) {
        case Outcome::playerBlackjack: return "Blackjack! You won!";
        case Outcome::playerWin: return "You won!";
        case Outcome::dealerWin: return "You lost.";
        case Outcome::playerBust: return "You busted.";
        case Outcome::dealerBust: return "The house busted. You won!";
        case Outcome::push: return "The game is a draw.";
        case Outcome::none: return "";
    }
    return "?";
}

int main() {
    cout << "Would you like to start the game? [yes/no]" << endl;
    string answer;
    getline(cin, answer);
    if (answer != "yes") {
        return 0;
    }

    cout << "Game started! Type exit to end the game." << endl;

    Game game;
    int roundNumber = 1;

    while (answer != "exit") {
        cout << endl << "--- Round " << roundNumber << " ---" << endl;
        roundNumber++;

        game.startRound();

        // player turn
        while (game.getState() == State::playerTurn) {
            cout << "The house shows: " << game.getDealer().getCards().front().toString() << endl;
            cout << "Your cards:" << endl;
            printHand(game.getPlayer());

            cout << "Hit or stand? [hit/stand]" << endl;
            if (!getline(cin, answer) || answer == "exit") {
                return 0;
            }

            if (answer == "hit") {
                game.hit();
            } else if (answer == "stand") {
                game.stand();
            } else {
                cout << "Type hit or stand." << endl;
            }
        }

        // dealer turn
        while (game.getState() == State::dealerTurn) {
            game.dealerStep();
        }

        // round ends
        cout << "The house has:" << endl;
        printHand(game.getDealer());
        cout << "Your cards:" << endl;
        printHand(game.getPlayer());
        cout << outcomeToString(game.getOutcome()) << endl;

        cout << endl << "Press enter for a new round, or type exit." << endl;
        if (!getline(cin, answer)) {
            break;
        }
    }

    return 0;
}

