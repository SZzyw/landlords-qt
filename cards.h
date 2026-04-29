#ifndef CARDS_H
#define CARDS_H

#include "card.h"

#include <QSet>
#include <QVector>

// 这个文件定义牌集合容器。
// 它负责维护一组牌的增删、统计、排序和随机取牌。
class Cards
{
public:
    // 排序方向。
    enum SortType {
        Asc,  // 从小到大排序。
        Desc  // 从大到小排序。
    };

    // 构造一个空牌组。
    Cards();

    // 向牌组中加入一张牌。
    void add(const Card &card);

    // 向牌组中加入另一组牌。
    void add(const Cards &cards);

    // 从牌组中移除一张牌。
    void remove(const Card &card);

    // 从牌组中移除另一组牌。
    void remove(const Cards &cards);

    // 使用 << 语法连续加入一张牌。
    Cards &operator <<(const Card &card);

    // 使用 << 语法连续加入一组牌。
    Cards &operator <<(const Cards &cards);

    // 返回当前牌组中的牌张数。
    int CardCount() const;

    // 清空整个牌组。
    void clear();

    // 返回牌组中的最小点数。
    Card::CardPoint MinPoint() const;

    // 统计指定点数一共有多少张。
    int PointCount(Card::CardPoint point) const;

    // 判断当前牌组是否完整包含另一组牌。
    bool contains(const Cards &cards) const;

    // 判断牌组是否为空。
    bool isEmpty() const;

    // 随机取出并移除一张牌。
    Card TakeRandCard();

    // 按指定方向返回排序后的牌序列。
    QVector<Card> SortCard(SortType type) const;

private:
    // 实际存放牌数据的集合容器。
    QSet<Card> setCards;
};

#endif // CARDS_H
