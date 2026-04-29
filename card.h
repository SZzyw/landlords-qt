#ifndef CARD_H
#define CARD_H

#include <QtGlobal>

// 这个文件定义一张扑克牌的数据结构。
// 它只描述“牌是什么”，不处理出牌规则和界面显示。
class Card
{
public:
    // 牌的花色。
    enum CardSuit {
        CardSuit_Begin, // 花色枚举起始占位。
        Diamond,        // 方块。
        club,           // 梅花。
        Heart,          // 红桃。
        Spade,          // 黑桃。
        CardSuit_End    // 花色枚举结束占位。
    };

    // 牌的点数。
    enum CardPoint {
        Card_Begin, // 点数枚举起始占位。
        Card_3,     // 3。
        Card_4,     // 4。
        Card_5,     // 5。
        Card_6,     // 6。
        Card_7,     // 7。
        Card_8,     // 8。
        Card_9,     // 9。
        Card_10,    // 10。
        Card_J,     // J。
        Card_Q,     // Q。
        Card_K,     // K。
        Card_A,     // A。
        Card_2,     // 2。
        Card_SJ,    // 小王。
        Card_BJ,    // 大王。
        Card_End    // 点数枚举结束占位。
    };

    // 构造一张默认牌。
    Card();

    // 用指定点数和花色构造一张牌。
    Card(CardPoint point, CardSuit suit);

    // 按点数从小到大比较两张牌，用于升序排序。
    static bool LessSort(const Card &card1, const Card &card2);

    // 按点数从大到小比较两张牌，用于降序排序。
    static bool GreaterSort(const Card &card1, const Card &card2);

    // 判断两张牌的点数和花色是否完全相同。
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
    // 当前这张牌的点数。
    CardPoint point;

    // 当前这张牌的花色。
    CardSuit suit;
};

// 为 Card 提供哈希函数，便于放入 QSet 等哈希容器。
uint qHash(const Card &card);

#endif // CARD_H
