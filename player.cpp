#include "player.h"

Player::Player(QObject *parent)
    : QObject{parent}
    , role(Farmer)
    , sex(Man)
    , score(0)
{
}

Player::Role Player::getRole() const
{
    return role;
}

void Player::setRole(Role newRole)
{
    role = newRole;
}

Player::Sex Player::getSex() const
{
    return sex;
}

void Player::setSex(Sex newSex)
{
    sex = newSex;
}

int Player::getScore() const
{
    return score;
}

void Player::setScore(int newScore)
{
    score = newScore;
}

void Player::storeDispatchCard(const Card &card)
{
    cards.add(card);
}

void Player::storeDispatchCard(const Cards &cards)
{
    this->cards.add(cards);
}

const Cards &Player::getCards() const
{
    return cards;
}

void Player::clear()
{
    cards.clear();
}

void Player::PlayHand(const Cards &cards)
{
    this->cards.remove(cards);
}
