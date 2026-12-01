#include "game.h"

#include <algorithm>

// money paid back for a hand, the stake included
int payout(Outcome outcome, int stake) {
    switch (outcome) {
        case Outcome::playerBlackjack: return stake + stake * 3 / 2;
        case Outcome::playerWin:
        case Outcome::dealerBust:      return stake * 2;
        case Outcome::push:            return stake;
        case Outcome::surrender:       return stake / 2;
        default:                       return 0;
    }
}

bool Game::canDeal() const {
    return state == State::ready || state == State::finished;
}

void Game::restore(int savedBalance, int savedBet, const Stats& savedStats) {
    if (state != State::ready) {
        return;
    }
    balance = savedBalance;
    stats = savedStats;
    refillIfBroke();
    setBet(savedBet);
}

// out of chips: a new bankroll right away, so the next bet can be
// chosen before the deal instead of playing the minimum
void Game::refillIfBroke() {
    if (balance < minBet) {
        balance = startBalance;
        bet = minBet;
        refilled = true;
    }
}

void Game::resetStats() {
    stats = Stats();
    stats.best = getBankroll();
}

int Game::getBankroll() const {
    if (canDeal()) {
        return balance;
    }
    int onTable = insuranceBet;
    for (int stake : stakes) {
        onTable += stake;
    }
    return balance + onTable;
}

void Game::setBet(int amount) {
    if (!canDeal()) {
        return;
    }

    // between minBet and the balance, in steps of minBet
    amount = std::min(amount, balance);
    amount -= amount % minBet;
    bet = std::max(amount, minBet);
}

void Game::startRound() {
    if (!canDeal()) {
        return;
    }

    setBet(bet);

    // reshuffle between rounds, never in the middle of a hand
    if (deck.needsShuffle()) {
        deck.reset();
    }

    dealer.clear();
    hands.assign(1, Hand());
    stakes.assign(1, bet);
    outcomes.assign(1, Outcome::none);
    current = 0;
    lastNet = 0;
    insuranceBet = 0;
    surrendered = false;
    refilled = false;
    round++;
    balance -= bet;

    // card dealing order
    // player - dealer - player - dealer
    hands[0].add(deck.draw());
    dealer.add(deck.draw());
    hands[0].add(deck.draw());
    dealer.add(deck.draw());

    // a player blackjack is paid right away
    if (hands[0].isBlackjack()) {
        decideOutcome();
        return;
    }

    // with an ace showing the player can buy insurance before the dealer peeks
    if (dealer.getCards()[0].getRank() == Rank::Ace) {
        state = State::insurance;
        return;
    }

    peek();
}

// the dealer checks the hidden card: a blackjack ends the round
void Game::peek() {
    if (dealer.isBlackjack()) {
        decideOutcome();
    } else {
        state = State::playerTurn;
    }
}

bool Game::canInsure() const {
    return state == State::insurance && balance >= stakes[0] / 2;
}

// insurance costs half the bet and pays 2 to 1 if the dealer has blackjack
void Game::takeInsurance() {
    if (!canInsure()) {
        return;
    }
    insuranceBet = stakes[0] / 2;
    balance -= insuranceBet;
    peek();
}

void Game::declineInsurance() {
    if (state != State::insurance) {
        return;
    }
    peek();
}

bool Game::canSurrender() const {
    return state == State::playerTurn
        && hands.size() == 1
        && hands[0].getCards().size() == 2;
}

// give up the hand and get half the bet back
void Game::surrender() {
    if (!canSurrender()) {
        return;
    }
    surrendered = true;
    decideOutcome();
}

void Game::hit() {
    if (state != State::playerTurn) {
        return;
    }

    Hand& hand = hands[current];
    hand.add(deck.draw());

    if (hand.isBust() || hand.value() == 21) {
        nextHand();
    }
}

void Game::stand() {
    if (state != State::playerTurn) {
        return;
    }

    nextHand();
}

bool Game::canDouble() const {
    return state == State::playerTurn
        && hands[current].getCards().size() == 2
        && balance >= stakes[current];
}

void Game::doubleDown() {
    if (!canDouble()) {
        return;
    }

    // double the bet, take exactly one more card
    balance -= stakes[current];
    stakes[current] *= 2;
    hands[current].add(deck.draw());
    nextHand();
}

bool Game::canSplit() const {
    if (state != State::playerTurn || hands.size() != 1) {
        return false;
    }

    const std::vector<Card>& cards = hands[0].getCards();
    return cards.size() == 2
        && cards[0].getRank() == cards[1].getRank()
        && balance >= stakes[0];
}

void Game::split() {
    if (!canSplit()) {
        return;
    }

    Card first = hands[0].getCards()[0];
    Card second = hands[0].getCards()[1];

    // two hands with the same bet, one more card each
    hands.assign(2, Hand());
    hands[0].add(first);
    hands[1].add(second);
    hands[0].add(deck.draw());
    hands[1].add(deck.draw());

    // a copy: assign() must not read from the vector it is filling
    int stake = stakes[0];
    balance -= stake;
    stakes.assign(2, stake);
    outcomes.assign(2, Outcome::none);

    // split aces get one card each and nothing more
    if (first.getRank() == Rank::Ace) {
        playerDone();
    } else if (hands[0].value() == 21) {
        nextHand();
    }
}

// the current hand is done: move to the next one
void Game::nextHand() {
    current++;

    // a hand with 21 after a split has nothing left to play
    while (current < hands.size() && hands[current].value() == 21) {
        current++;
    }
    if (current >= hands.size()) {
        playerDone();
    }
}

// all hands are done: the dealer plays, unless every hand is bust
void Game::playerDone() {
    current = hands.size() - 1;

    bool allBust = std::all_of(hands.begin(), hands.end(),
                               [](const Hand& h) { return h.isBust(); });
    if (allBust) {
        decideOutcome();
    } else {
        // the dealer plays one card at a time with dealerStep()
        state = State::dealerTurn;
    }
}

void Game::dealerStep() {
    if (state != State::dealerTurn) {
        return;
    }

    // dealer hits till 17
    if (dealer.value() < 17) {
        dealer.add(deck.draw());
    }

    if (dealer.value() >= 17) {
        decideOutcome();
    }
}

// natural is false after a split: then 21 with two cards is not a blackjack
Outcome Game::resultOf(const Hand& hand, bool natural) const {
    bool playerBlackjack = natural && hand.isBlackjack();
    int p = hand.value();
    int d = dealer.value();

    if (surrendered) {
        return Outcome::surrender;
    } else if (hand.isBust()) {
        return Outcome::playerBust;
    } else if (playerBlackjack && dealer.isBlackjack()) {
        return Outcome::push;
    } else if (playerBlackjack) {
        return Outcome::playerBlackjack;
    } else if (dealer.isBlackjack()) {
        return Outcome::dealerWin;
    } else if (dealer.isBust()) {
        return Outcome::dealerBust;
    } else if (p > d) {
        return Outcome::playerWin;
    } else if (p < d) {
        return Outcome::dealerWin;
    }
    return Outcome::push;
}

void Game::countHand(Outcome outcome) {
    stats.hands++;
    switch (outcome) {
        case Outcome::playerBlackjack:
            stats.blackjacks++;
            stats.won++;
            break;
        case Outcome::playerWin:
        case Outcome::dealerBust:
            stats.won++;
            break;
        case Outcome::push:
            stats.pushed++;
            break;
        default:
            stats.lost++;
            break;
    }
}

void Game::decideOutcome() {
    state = State::finished;

    bool natural = (hands.size() == 1);
    int paid = 0;
    int staked = 0;
    for (std::size_t i = 0; i < hands.size(); i++) {
        outcomes[i] = resultOf(hands[i], natural);
        paid += payout(outcomes[i], stakes[i]);
        staked += stakes[i];
        countHand(outcomes[i]);
    }

    // the insurance bet and its 2 to 1 win
    staked += insuranceBet;
    if (insuranceBet > 0 && dealer.isBlackjack()) {
        paid += insuranceBet * 3;
    }

    balance += paid;
    lastNet = paid - staked;
    stats.best = std::max(stats.best, balance);

    refillIfBroke();

    // keep the next bet affordable
    setBet(bet);
}
