#include "deck.h"

#include <algorithm>

const Rank allRanks[] = {
    Rank::Two, 
    Rank::Three, 
    Rank::Four, 
    Rank::Five, 
    Rank::Six,
    Rank::Seven, 
    Rank::Eight, 
    Rank::Nine, 
    Rank::Ten,
    Rank::Jack, 
    Rank::Queen, 
    Rank::King, 
    Rank::Ace
};

const Suit allSuits[] = {
    Suit::Hearts, 
    Suit::Diamonds, 
    Suit::Clubs, 
    Suit::Spades
};

void Deck::reset() {
    cards.clear();
    for (int d = 0; d < deckCount; d++) {
        for (Rank r : allRanks) {
            for (Suit s : allSuits) {
                cards.push_back(Card(r, s));
            }
        }
    }
    shuffle();
}

void Deck::shuffle() {
    std::shuffle(cards.begin(), cards.end(), rng);
}

Card Deck::draw() {
    if (cards.empty()) {
        reset();
    }
    Card c = cards.back();
    cards.pop_back();
    return c;
}
