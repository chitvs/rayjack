#pragma once

#include <vector>

#include "card.h"

class Hand {
    private:
        std::vector<Card> cards;

    public:
        void add(Card c) {
            cards.push_back(c);
        }

        void clear() {
            cards.clear();
        }

        // Getters
        const std::vector<Card>& getCards() const {
            return cards;
        }

        int value() const;
        bool isBlackjack() const;

        bool isBust() const {
            return value() > 21;
        }
};
