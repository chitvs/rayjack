#include <initializer_list>
#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "deck.h"
#include "game.h"
#include "hand.h"
#include "save.h"

int failures = 0;

void check(bool ok, const std::string& name) {
    if (!ok) {
        std::cout << "FAIL: " << name << std::endl;
        failures++;
    }
}

Hand makeHand(std::initializer_list<Rank> ranks) {
    Hand hand;
    for (Rank r : ranks) {
        hand.add(Card(r, Suit::Spades));
    }
    return hand;
}

void testHand() {
    check(makeHand({}).value() == 0, "empty hand is 0");
    check(makeHand({Rank::Ace, Rank::King}).value() == 21, "A K is 21");
    check(makeHand({Rank::Ace, Rank::King}).isBlackjack(), "A K is blackjack");
    check(makeHand({Rank::Ace, Rank::Ace, Rank::Nine}).value() == 21, "A A 9 is 21");
    check(!makeHand({Rank::Seven, Rank::Seven, Rank::Seven}).isBlackjack(), "7 7 7 is not blackjack");
    check(makeHand({Rank::Ace, Rank::Six, Rank::Ten}).value() == 17, "A 6 10 is 17");
    check(makeHand({Rank::Ace, Rank::Ace, Rank::Ace, Rank::Ace}).value() == 14, "A A A A is 14");
    check(makeHand({Rank::King, Rank::Queen, Rank::Five}).isBust(), "K Q 5 busts");
    check(!makeHand({Rank::King, Rank::Queen}).isBust(), "K Q does not bust");
}

void testDeck() {
    Deck deck;
    const int shoe = deckCount * 52;
    check(!deck.needsShuffle(), "a full shoe needs no shuffle");

    std::map<std::pair<int, int>, int> seen;
    for (int drawn = 1; drawn <= shoe; drawn++) {
        Card c = deck.draw();
        seen[{static_cast<int>(c.getRank()), static_cast<int>(c.getSuit())}]++;
        if (drawn == shoe - 78) {
            check(!deck.needsShuffle(), "a quarter of the shoe left: no shuffle yet");
        }
        if (drawn == shoe - 77) {
            check(deck.needsShuffle(), "less than a quarter left: shuffle");
        }
    }
    check(seen.size() == 52, "the shoe has all 52 cards");
    bool six = true;
    for (const auto& entry : seen) {
        six = six && entry.second == deckCount;
    }
    check(six, "each card is in the shoe once per deck");
}

// a game whose deck deals the given ranks first, then only twos
Game stackedGame(std::initializer_list<Rank> ranks) {
    std::vector<Card> cards;
    for (Rank r : ranks) {
        cards.push_back(Card(r, Suit::Hearts));
    }
    while (cards.size() < static_cast<std::size_t>(deckCount * 52)) {
        cards.push_back(Card(Rank::Two, Suit::Clubs));
    }
    return Game(Deck(cards));
}

void playDealer(Game& game) {
    while (game.getState() == State::dealerTurn) {
        game.dealerStep();
    }
}

// cards are dealt player, dealer, player, dealer, then in order
void testGame() {
    // blackjack pays 3 to 2
    Game g1 = stackedGame({Rank::Ace, Rank::Nine, Rank::King, Rank::Seven});
    g1.startRound();
    check(g1.getOutcomes()[0] == Outcome::playerBlackjack, "A K is a blackjack");
    check(g1.getBalance() == 1015, "blackjack pays 3 to 2");

    // a win pays 1 to 1
    Game g2 = stackedGame({Rank::Ten, Rank::Ten, Rank::Nine, Rank::Seven});
    g2.startRound();
    g2.stand();
    playDealer(g2);
    check(g2.getOutcomes()[0] == Outcome::playerWin, "19 beats 17");
    check(g2.getBalance() == 1010, "a win pays 1 to 1");

    // a bust loses and the dealer does not play
    Game g3 = stackedGame({Rank::Ten, Rank::Ten, Rank::Six, Rank::Seven, Rank::King});
    g3.startRound();
    g3.hit();
    check(g3.getState() == State::finished, "a bust ends the round");
    check(g3.getOutcomes()[0] == Outcome::playerBust, "26 is a bust");
    check(g3.getBalance() == 990, "a bust loses the bet");

    // a push gives the bet back
    Game g4 = stackedGame({Rank::Ten, Rank::Ten, Rank::Eight, Rank::Eight});
    g4.startRound();
    g4.stand();
    playDealer(g4);
    check(g4.getOutcomes()[0] == Outcome::push, "18 against 18 is a push");
    check(g4.getBalance() == 1000, "a push gives the bet back");

    // double down: double bet, one card
    Game g5 = stackedGame({Rank::Five, Rank::Ten, Rank::Six, Rank::Seven, Rank::Ten});
    g5.startRound();
    check(g5.canDouble(), "can double on two cards");
    g5.doubleDown();
    playDealer(g5);
    check(g5.getHands()[0].getCards().size() == 3, "double takes one card");
    check(g5.getStakes()[0] == 20, "double doubles the bet");
    check(g5.getBalance() == 1020, "a doubled win pays twice");

    // split: two hands, played one after the other
    Game g6 = stackedGame({Rank::Eight, Rank::Ten, Rank::Eight, Rank::Seven, Rank::Three, Rank::Ten});
    g6.startRound();
    check(g6.canSplit(), "can split two eights");
    g6.split();
    check(g6.getHands().size() == 2, "split makes two hands");
    check(g6.getHands()[0].value() == 11 && g6.getHands()[1].value() == 18, "one card to each hand");
    g6.stand();
    check(g6.getCurrent() == 1, "stand moves to the second hand");
    g6.stand();
    playDealer(g6);
    check(g6.getOutcomes()[0] == Outcome::dealerWin, "11 loses to 17");
    check(g6.getOutcomes()[1] == Outcome::playerWin, "18 beats 17");
    check(g6.getBalance() == 1000, "one hand won, one lost");

    // split aces: one card each, and 21 is not a blackjack
    Game g7 = stackedGame({Rank::Ace, Rank::Ten, Rank::Ace, Rank::Seven, Rank::King, Rank::Nine});
    g7.startRound();
    g7.split();
    check(g7.getState() == State::dealerTurn, "split aces stand at once");
    playDealer(g7);
    check(g7.getOutcomes()[0] == Outcome::playerWin, "21 after a split is not a blackjack");
    check(g7.getBalance() == 1020, "both split aces win 1 to 1");

    // 21 after a split stands by itself
    Game g10 = stackedGame({Rank::Ten, Rank::Nine, Rank::Ten, Rank::Seven, Rank::Ace, Rank::Five});
    g10.startRound();
    g10.split();
    check(g10.getCurrent() == 1, "a split hand with 21 is skipped");
    Game g11 = stackedGame({Rank::Ten, Rank::Nine, Rank::Ten, Rank::Seven, Rank::Ace, Rank::Ace});
    g11.startRound();
    g11.split();
    check(g11.getState() == State::dealerTurn, "two split hands with 21: the dealer plays");
    Game g12 = stackedGame({Rank::Ten, Rank::Nine, Rank::Ten, Rank::Seven, Rank::Five, Rank::Ace});
    g12.startRound();
    g12.split();
    g12.stand();
    check(g12.getState() == State::dealerTurn, "the second hand with 21 is skipped too");

    // bets stay between the minimum and the balance
    Game g8;
    g8.setBet(55);
    check(g8.getBet() == 50, "bets go in steps of 10");
    g8.setBet(5);
    check(g8.getBet() == minBet, "the minimum bet is 10");
    g8.setBet(5000);
    check(g8.getBet() == startBalance, "the bet is at most the balance");

    // out of chips: a new bankroll
    Game g9 = stackedGame({Rank::Ten, Rank::Ten, Rank::Six, Rank::Seven, Rank::King});
    g9.setBet(1000);
    g9.startRound();
    g9.hit();
    check(g9.getBalance() == startBalance, "a new bankroll as soon as the chips run out");
    check(g9.wasRefilled(), "the new bankroll is reported");
    check(g9.getBet() == minBet, "the bet goes back to the minimum after a new bankroll");
    check(g9.canDeal(), "the bet can be chosen before the next deal");
    g9.setBet(200);
    g9.startRound();
    check(g9.getStakes()[0] == 200, "the chosen bet is played, not the minimum");
    check(!g9.wasRefilled(), "the new bankroll message goes away at the next deal");

    // an old save with no chips left loads with a new bankroll
    Game g13;
    g13.restore(0, 500, Stats());
    check(g13.getBalance() == startBalance, "a save with no chips gets a new bankroll");
}

// insurance, surrender, the dealer peek, stats and saving
void testExtras() {
    // insurance taken, the dealer has blackjack: the insurance pays 2 to 1
    Game g1 = stackedGame({Rank::Ten, Rank::Ace, Rank::Nine, Rank::King});
    g1.startRound();
    check(g1.getState() == State::insurance, "an ace showing offers insurance");
    g1.takeInsurance();
    check(g1.getState() == State::finished, "a dealer blackjack ends the round");
    check(g1.getOutcomes()[0] == Outcome::dealerWin, "the dealer blackjack wins");
    check(g1.getBalance() == 1000, "insurance makes up for the lost bet");

    // insurance declined, the dealer has blackjack
    Game g2 = stackedGame({Rank::Ten, Rank::Ace, Rank::Nine, Rank::King});
    g2.startRound();
    g2.declineInsurance();
    check(g2.getBalance() == 990, "without insurance the bet is lost");

    // insurance taken, no dealer blackjack: the insurance is lost, the game goes on
    Game g3 = stackedGame({Rank::Ten, Rank::Ace, Rank::Nine, Rank::Six});
    g3.startRound();
    g3.takeInsurance();
    check(g3.getState() == State::playerTurn, "no dealer blackjack: the player plays");
    g3.stand();
    playDealer(g3);
    check(g3.getOutcomes()[0] == Outcome::playerWin, "19 beats a soft 17");
    check(g3.getBalance() == 1005, "the win minus the lost insurance");

    // a ten showing: the dealer peeks at once
    Game g4 = stackedGame({Rank::Ten, Rank::King, Rank::Nine, Rank::Ace});
    g4.startRound();
    check(g4.getState() == State::finished, "a dealer blackjack under a ten ends the round");
    check(g4.getBalance() == 990, "the bet is lost to the dealer blackjack");

    // surrender gives half the bet back
    Game g5 = stackedGame({Rank::Ten, Rank::Ten, Rank::Six, Rank::Seven});
    g5.startRound();
    check(g5.canSurrender(), "can surrender on the first two cards");
    check(g5.getBankroll() == 1000, "the bankroll counts the bet on the table");
    g5.surrender();
    check(g5.getOutcomes()[0] == Outcome::surrender, "surrender ends the hand");
    check(g5.getBalance() == 995, "surrender gives half the bet back");

    // stats
    Game g6 = stackedGame({Rank::Ace, Rank::Nine, Rank::King, Rank::Seven});
    g6.startRound();
    const Stats& stats = g6.getStats();
    check(stats.hands == 1 && stats.won == 1 && stats.blackjacks == 1, "a blackjack is counted");
    check(stats.best == 1015, "the best balance is kept");

    // save and load
    const std::string path = "rayjack-test-save.txt";
    Settings saved;
    saved.speed = 2;
    saved.sound = false;
    saveGame(g6, saved, path);
    Game loaded;
    Settings settings;
    check(loadGame(loaded, settings, path), "the save file is read");
    check(settings.speed == 2, "the speed is loaded");
    check(!settings.sound, "the sound setting is loaded");
    check(loaded.getBalance() == 1015, "the balance is loaded");
    check(loaded.getStats().blackjacks == 1, "the stats are loaded");
    std::remove(path.c_str());

    // reset stats
    g6.resetStats();
    check(g6.getStats().hands == 0 && g6.getStats().blackjacks == 0, "reset clears the stats");
    check(g6.getStats().best == g6.getBalance(), "after a reset the best is the balance now");
    Game fresh;
    check(!loadGame(fresh, settings, path), "no save file: a new game");
}

int main() {
    testHand();
    testDeck();
    testGame();
    testExtras();

    if (failures == 0) {
        std::cout << "all tests passed" << std::endl;
        return 0;
    }
    std::cout << failures << " tests failed" << std::endl;
    return 1;
}
