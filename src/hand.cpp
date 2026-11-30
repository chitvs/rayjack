#include "hand.h"

int cardValue(Rank r) {
    switch (r) {
        case Rank::Jack:
        case Rank::Queen:
        case Rank::King:  return 10;
        case Rank::Ace:   return 1;
        default:          return static_cast<int>(r);
    }
}

int Hand::value() const {
    int total = 0;
    bool hasAce = false;

    for (const Card& c : cards) {
        total += cardValue(c.getRank());
        if (c.getRank() == Rank::Ace) {
            hasAce = true;
        }
    }

    // ace can be 21
    if (hasAce && total + 10 <= 21) {
        total += 10;
    }

    return total;
}

bool Hand::isBlackjack() const {
    return cards.size() == 2 && value() == 21;
}
