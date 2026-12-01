#pragma once

#include <cstddef>
#include <random>
#include <vector>

#include "card.h"

// a shoe of six decks, like at most casino tables
const int deckCount = 6;

class Deck {
    private:
        std::vector<Card> cards;
        std::mt19937 rng; // random generator

    public:
        // Constructor
        Deck() : rng(std::random_device{}()) {
            reset();
        }

        // Stacked deck for tests: cards are drawn in the given order
        explicit Deck(const std::vector<Card>& order)
            : cards(order.rbegin(), order.rend()), rng(0) {}

        void reset();
        void shuffle();
        Card draw();

        // cut card: reshuffle when less than a quarter of the shoe is left
        bool needsShuffle() const {
            return cards.size() < static_cast<std::size_t>(deckCount * 52 / 4);
        }
};
