#pragma once

#include "deck.h"
#include "hand.h"

// Game state
enum class State {
    ready,
    playerTurn,
    dealerTurn,
    finished
};

// Round outcome
enum class Outcome {
    none,
    playerBlackjack,
    playerWin,
    dealerWin,
    playerBust,
    dealerBust,
    push
};

class Game {
    private:
        Deck deck;
        Hand player;
        Hand dealer;
        State state;
        Outcome outcome;

        void decideOutcome();

    public:
        // Constructor
        Game() : state(State::ready), outcome(Outcome::none) {}

        void startRound();
        void hit();
        void stand();
        void dealerStep();

        // Getters
        State getState() const {
            return state;
        }

        Outcome getOutcome() const {
            return outcome;
        }

        const Hand& getPlayer() const {
            return player;
        }

        const Hand& getDealer() const {
            return dealer;
        }
};
