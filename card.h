#ifndef CARD_H
#define CARD_H

#include <QtGlobal>

// 文件说明：
// Card 表示一张扑克牌，包含点数和花色两个维度。
class Card
{
public:
    // 扑克牌的花色定义。
    enum CardSuit {
        CardSuit_Begin, // 花色范围起始占位
        Diamond,        // 方块
        club,           // 梅花
        Heart,          // 红桃
        Spade,          // 黑桃
        CardSuit_End    // 花色范围结束占位
    };

    // 扑克牌的点数定义。
    enum CardPoint {
        Card_Begin, // 点数范围起始占位
        Card_3,
        Card_4,
        Card_5,
        Card_6,
        Card_7,
        Card_8,
        Card_9,
        Card_10,
        Card_J,
        Card_Q,
        Card_K,
        Card_A,
        Card_2,
        Card_SJ,    // 小王
        Card_BJ,    // 大王
        Card_End    // 点数范围结束占位
    };

    // 构造一张默认牌。
    Card();

    // 用指定点数和花色构造一张牌。
    Card(CardPoint point, CardSuit suit);

    // 按从小到大的规则比较两张牌。
    static bool LessSort(const Card &card1, const Card &card2);

    // 按从大到小的规则比较两张牌。
    static bool GreaterSort(const Card &card1, const Card &card2);

    // 判断两张牌是否完全相同。
    bool operator ==(const Card &card) const;

    // 读取当前牌的点数。
    CardPoint getPoint() const;

    // 设置当前牌的点数。
    void setPoint(CardPoint newPoint);

    // 读取当前牌的花色。
    CardSuit getSuit() const;

    // 设置当前牌的花色。
    void setSuit(CardSuit newSuit);

private:
    // 这张牌的点数。
    CardPoint point;

    // 这张牌的花色。
    CardSuit suit;
};

// 为 Card 提供哈希函数，便于放入 QSet 等容器。
uint qHash(const Card &card);

#endif // CARD_H
