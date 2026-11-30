#include "game.h"

void Game::startRound() {
    if (state == State::playerTurn) {
        return;
    }

    player.clear();
    dealer.clear();
    outcome = Outcome::none;

    // card dealing order
    // player - dealer - player - dealer
    player.add(deck.draw());
    dealer.add(deck.draw());
    player.add(deck.draw());
    dealer.add(deck.draw());

    // blackjack right away
    if (player.isBlackjack() || dealer.isBlackjack()) {
        decideOutcome();
        return;
    }

    state = State::playerTurn;
}

void Game::hit() {
    if (state != State::playerTurn) {
        return;
    }

    player.add(deck.draw());

    if (player.isBust()) {
        decideOutcome();
    } else if (player.value() == 21) {
        stand();
    }
}

void Game::stand() {
    if (state != State::playerTurn) {
        return;
    }

    // dealer hits till 17
    while (dealer.value() < 17) {
        dealer.add(deck.draw());
    }

    decideOutcome();
}

void Game::decideOutcome() {
    state = State::finished;

    int p = player.value();
    int d = dealer.value();

    if (player.isBust()) {
        outcome = Outcome::playerBust;
    } else if (player.isBlackjack() && dealer.isBlackjack()) {
        outcome = Outcome::push;
    } else if (player.isBlackjack()) {
        outcome = Outcome::playerBlackjack;
    } else if (dealer.isBlackjack()) {
        outcome = Outcome::dealerWin;
    } else if (dealer.isBust()) {
        outcome = Outcome::dealerBust;
    } else if (p > d) {
        outcome = Outcome::playerWin;
    } else if (p < d) {
        outcome = Outcome::dealerWin;
    } else {
        outcome = Outcome::push;
    }
}
