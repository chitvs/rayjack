#pragma once

#include <random>
#include <vector>

#include "card.h"

class Deck {
    private:
        std::vector<Card> cards;
        std::mt19937 rng; // random generator

    public:
        // Constructor
        Deck() : rng(std::random_device{}()) {
            reset();
        }

        void reset();
        void shuffle();
        Card draw();
};
