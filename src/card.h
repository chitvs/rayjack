#pragma once

#include <string>

enum class Rank {
    Two = 2,
    Three,
    Four,
    Five,
    Six,
    Seven,
    Eight,
    Nine,
    Ten,
    Jack,
    Queen,
    King,
    Ace
};

enum class Suit {
    Hearts,
    Diamonds,
    Clubs,
    Spades
};

class Card {
    private:
        Rank rank;
        Suit suit;

    public:
        // Constructor
        Card(Rank r, Suit s) : rank(r), suit(s) {}

        // Getters
        Rank getRank() const {
            return rank;
        }

        Suit getSuit() const {
            return suit;
        }

        std::string toString() const;
};
