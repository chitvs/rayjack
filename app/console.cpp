#include <cstdlib>
#include <iostream>
#include <string>

#include "game.h"
#include "save.h"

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
        case Outcome::surrender: return "You surrendered.";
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
    string path = savePath();
    Settings settings;  // not used here, kept for the window version
    loadGame(game, settings, path);
    int roundNumber = 1;

    while (answer != "exit") {
        cout << endl << "--- Round " << roundNumber << " ---" << endl;
        roundNumber++;

        // bet
        cout << "Balance: " << game.getBalance() << endl;
        cout << "Your bet? [enter for " << game.getBet() << "]" << endl;
        if (!getline(cin, answer) || answer == "exit") {
            saveGame(game, settings, path);
            return 0;
        }
        if (!answer.empty()) {
            game.setBet(atoi(answer.c_str()));
        }

        game.startRound();

        // insurance, when the dealer shows an ace
        if (game.getState() == State::insurance) {
            cout << "The house shows: " << game.getDealer().getCards().front().toString() << endl;
            if (game.canInsure()) {
                cout << "Insurance for " << game.getStakes()[0] / 2 << "? [yes/no]" << endl;
                if (!getline(cin, answer) || answer == "exit") {
                    saveGame(game, settings, path);
                    return 0;
                }
            } else {
                answer = "no";
            }
            if (answer == "yes") {
                game.takeInsurance();
            } else {
                game.declineInsurance();
            }
        }

        // player turn, one hand at a time
        while (game.getState() == State::playerTurn) {
            const vector<Hand>& hands = game.getHands();
            size_t i = game.getCurrent();

            cout << "The house shows: " << game.getDealer().getCards().front().toString() << endl;
            if (hands.size() > 1) {
                cout << "Hand " << i + 1 << " of " << hands.size() << endl;
            }
            cout << "Your cards:" << endl;
            printHand(hands[i]);

            string options = "hit/stand";
            if (game.canDouble()) {
                options += "/double";
            }
            if (game.canSplit()) {
                options += "/split";
            }
            if (game.canSurrender()) {
                options += "/surrender";
            }
            cout << "What do you do? [" << options << "]" << endl;
            if (!getline(cin, answer) || answer == "exit") {
                saveGame(game, settings, path);
                return 0;
            }

            if (answer == "hit") {
                game.hit();
            } else if (answer == "stand") {
                game.stand();
            } else if (answer == "double" && game.canDouble()) {
                game.doubleDown();
            } else if (answer == "split" && game.canSplit()) {
                game.split();
            } else if (answer == "surrender" && game.canSurrender()) {
                game.surrender();
            } else {
                cout << "Type one of: " << options << endl;
            }
        }

        // dealer turn
        while (game.getState() == State::dealerTurn) {
            game.dealerStep();
        }

        // round ends
        cout << "The house has:" << endl;
        printHand(game.getDealer());

        const vector<Hand>& hands = game.getHands();
        for (size_t i = 0; i < hands.size(); i++) {
            cout << (hands.size() > 1 ? "Hand " + to_string(i + 1) + ":" : "Your cards:") << endl;
            printHand(hands[i]);
            cout << outcomeToString(game.getOutcomes()[i]) << endl;
        }

        int net = game.getLastNet();
        if (net > 0) {
            cout << "You won " << net << "." << endl;
        } else if (net < 0) {
            cout << "You lost " << -net << "." << endl;
        }
        if (game.getInsuranceBet() > 0) {
            cout << (game.getDealer().isBlackjack() ? "The insurance pays 2 to 1." : "The insurance is lost.") << endl;
        }
        if (game.wasRefilled()) {
            cout << "Out of chips: a new bankroll of " << startBalance << "." << endl;
        }
        cout << "Balance: " << game.getBalance() << endl;
        saveGame(game, settings, path);

        cout << endl << "Press enter for a new round, or type exit." << endl;
        if (!getline(cin, answer)) {
            break;
        }
    }

    return 0;
}
