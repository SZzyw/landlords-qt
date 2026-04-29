#include "card.h"

#include <QHashFunctions>

Card::Card()
    : point(Card_Begin)
    , suit(CardSuit_Begin)
{

}

Card::Card(CardPoint point, CardSuit suit)
{
    this->point=point;
    this->suit=suit;
}

bool Card::LessSort(const Card &card1, const Card &card2)
{
    if(card1.point!=card2.point)
        return card1.point<card2.point;
    return card1.suit<card2.suit;
}

bool Card::GreaterSort(const Card &card1, const Card &card2)
{
    if(card1.point!=card2.point)
        return card1.point>card2.point;
    return card1.suit>card2.suit;
}

bool Card::operator ==(const Card &card) const
{
    if(this->point==card.point&&this->suit==card.suit)
        return true;
    return false;
}

Card::CardPoint Card::getPoint() const
{
    return point;
}

void Card::setPoint(CardPoint newPoint)
{
    point = newPoint;
}

Card::CardSuit Card::getSuit() const
{
    return suit;
}

void Card::setSuit(CardSuit newSuit)
{
    suit = newSuit;
}

uint qHash(const Card &card)
{
    return (qHash(card.getPoint())*13331)^qHash(card.getSuit());
}
