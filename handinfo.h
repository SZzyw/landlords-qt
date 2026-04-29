#ifndef HANDINFO_H
#define HANDINFO_H

// 文件说明：
// HandInfo 保存一手牌分析后的结构化结果。
class HandInfo
{
public:
    // 牌型分类。
    enum HandType {
        Invalid,      // 非法牌型
        Single,       // 单张
        Pair,         // 对子
        Triple,       // 三张
        TripleSingle, // 三带一
        TriplePair,   // 三带二
        Straight,     // 顺子
        PairStraight, // 连对
        Plane,        // 飞机
        Bomb,         // 炸弹
        JokerBomb     // 王炸
    };

    // 构造一个默认的牌型分析结果。
    HandInfo();

    // 判断当前分析结果是否为有效牌型。
    bool isValid() const;

    // 当前分析出的牌型。
    HandType type;

    // 主牌点数，用于比较大小。
    int mainPoint;

    // 连续牌型的长度，例如顺子长度、连对段数。
    int chainLength;

    // 这手牌的总张数。
    int cardCount;
};

#endif // HANDINFO_H
