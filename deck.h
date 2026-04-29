#ifndef DECK_H
#define DECK_H

#include "cards.h"

// 文件说明：
// Deck 负责维护当前一局里尚未发出的整副牌，并提供重置、摸牌和读取剩余牌的能力。
class Deck
{
public:
    // 构造一个空牌堆对象。
    Deck();

    // 重置为一副完整的新牌。
    void reset();

    // 随机摸出一张牌，并从牌堆中移除。
    Card takeOneCard();

    // 读取当前尚未发出的剩余牌。
    Cards remainingCards() const;

private:
    // 当前牌堆中尚未发出的全部牌。
    Cards cards;
};

#endif // DECK_H
