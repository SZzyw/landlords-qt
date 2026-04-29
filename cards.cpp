#include "cards.h"

#include <QRandomGenerator>

#include <algorithm>

Cards::Cards() {}

void Cards::add(const Card &card)
{
    this->setCards.insert(card);
}

void Cards::add(const Cards &cards)
{
    this->setCards.unite(cards.setCards);
}

void Cards::remove(const Card &card)
{
    this->setCards.remove(card);
}

void Cards::remove(const Cards &cards)
{
    this->setCards.subtract(cards.setCards);
}

Cards &Cards::operator <<(const Cards &cards)
{
    this->setCards.unite(cards.setCards);
    return *this;
}

Cards &Cards::operator <<(const Card &card)
{
    this->setCards.insert(card);
    return *this;
}

int Cards::CardCount() const
{
    return this->setCards.size();
}

void Cards::clear()
{
    this->setCards.clear();
}

Card::CardPoint Cards::MinPoint() const
{
    Card::CardPoint mmin=Card::CardPoint::Card_End;
    for(auto it:this->setCards){
        mmin=std::min(mmin,it.getPoint());
    }
    return this->setCards.isEmpty()?Card::Card_Begin:mmin;
}

int Cards::PointCount(Card::CardPoint point) const
{
    int sum=0;
    for(auto it:this->setCards){
        if(it.getPoint()==point)
            sum++;
    }
    return sum;
}

bool Cards::contains(const Cards &cards) const
{
    for(const auto &card:cards.setCards){
        if(!this->setCards.contains(card)){
            return false;
        }
    }
    return true;
}

bool Cards::isEmpty() const
{
    return this->setCards.isEmpty();
}

Card Cards::TakeRandCard()
{
    if(this->setCards.isEmpty()){
        return Card();
    }
    int value=QRandomGenerator::global()->bounded(this->setCards.size());
    QSet<Card>::iterator it=this->setCards.begin();
    while(value--)
        it++;
    Card card=*it;
    this->setCards.erase(it);
    return card;
}

QVector<Card> Cards::SortCard(SortType type) const
{
    QVector<Card> vcard;
    for(auto it:this->setCards){
        vcard.push_back(it);
    }
    if(type==this->SortType::Asc)
        std::sort(vcard.begin(),vcard.end(),Card::LessSort);
    else
        std::sort(vcard.begin(),vcard.end(),Card::GreaterSort);
    return vcard;
}

