#include "deck.h"

Deck::Deck()
{
}

void Deck::reset()
{
    cards.clear();
    for (int point = Card::Card_Begin + 1; point < Card::Card_SJ; ++point) {
        for (int suit = Card::CardSuit_Begin + 1; suit < Card::CardSuit_End; ++suit) {
            cards.add(Card(static_cast<Card::CardPoint>(point),
                           static_cast<Card::CardSuit>(suit)));
        }
    }

    cards.add(Card(Card::Card_SJ, Card::CardSuit_End));
    cards.add(Card(Card::Card_BJ, Card::CardSuit_End));
}

Card Deck::takeOneCard()
{
    return cards.TakeRandCard();
}

Cards Deck::remainingCards() const
{
    return cards;
}
