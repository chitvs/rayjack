#pragma once

#include <cstddef>
#include <vector>

#include "deck.h"
#include "hand.h"

// Game state
enum class State {
    ready,
    insurance,   // the dealer shows an ace: insurance is offered
    playerTurn,
    dealerTurn,
    finished
};

// Result of one player hand
enum class Outcome {
    none,
    playerBlackjack,
    playerWin,
    dealerWin,
    playerBust,
    dealerBust,
    push,
    surrender
};

// Money
const int startBalance = 1000;
const int minBet = 10;

// Counted over all the rounds, and saved between games
struct Stats {
    int hands = 0;
    int won = 0;
    int lost = 0;
    int pushed = 0;
    int blackjacks = 0;
    int best = startBalance;    // the highest balance reached
};

class Game {
    private:
        Deck deck;
        Hand dealer;
        std::vector<Hand> hands;        // the player's hands, two after a split
        std::vector<int> stakes;        // the bet on each hand
        std::vector<Outcome> outcomes;  // the result of each hand
        std::size_t current;            // the hand being played
        State state;
        int balance;
        int bet;                        // the bet for the next round
        int lastNet;                    // money won or lost in the last round
        int round;                      // how many rounds were dealt
        int insuranceBet;               // 0 if insurance was not taken
        bool surrendered;
        bool refilled;                  // the last round ended out of chips: a new bankroll was given
        Stats stats;

        void refillIfBroke();

        void peek();
        void nextHand();
        void playerDone();
        Outcome resultOf(const Hand& hand, bool natural) const;
        void countHand(Outcome outcome);
        void decideOutcome();

    public:
        // Constructors: the second one takes a stacked deck, for tests
        Game() : Game(Deck()) {}

        explicit Game(Deck d)
            : deck(d), hands(1), stakes(1, 0), outcomes(1, Outcome::none), current(0),
              state(State::ready), balance(startBalance), bet(minBet), lastNet(0), round(0),
              insuranceBet(0), surrendered(false), refilled(false) {}

        // brings back a saved game, before the first round
        void restore(int savedBalance, int savedBet, const Stats& savedStats);

        // starts the stats again from now
        void resetStats();

        void setBet(int amount);
        void startRound();
        void hit();
        void stand();
        void doubleDown();
        void split();
        void surrender();
        void takeInsurance();
        void declineInsurance();
        void dealerStep();

        bool canDeal() const;
        bool canDouble() const;
        bool canSplit() const;
        bool canSurrender() const;
        bool canInsure() const;

        // the balance plus the bets still on the table
        int getBankroll() const;

        // Getters
        State getState() const {
            return state;
        }

        const Hand& getDealer() const {
            return dealer;
        }

        const std::vector<Hand>& getHands() const {
            return hands;
        }

        const std::vector<int>& getStakes() const {
            return stakes;
        }

        const std::vector<Outcome>& getOutcomes() const {
            return outcomes;
        }

        std::size_t getCurrent() const {
            return current;
        }

        int getBalance() const {
            return balance;
        }

        int getBet() const {
            return bet;
        }

        int getLastNet() const {
            return lastNet;
        }

        int getRound() const {
            return round;
        }

        int getInsuranceBet() const {
            return insuranceBet;
        }

        bool wasRefilled() const {
            return refilled;
        }

        const Stats& getStats() const {
            return stats;
        }
};
