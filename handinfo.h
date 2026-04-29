#ifndef HANDINFO_H
#define HANDINFO_H

// 这个文件定义牌型分析结果。
// 它是 HandLogic 分析一手牌后返回的结构化描述。
class HandInfo
{
public:
    // 牌型分类。
    enum HandType {
        Invalid,      // 非法牌型。
        Single,       // 单张。
        Pair,         // 对子。
        Triple,       // 三张。
        TripleSingle, // 三带一。
        TriplePair,   // 三带二。
        Straight,     // 顺子。
        PairStraight, // 连对。
        Plane,        // 飞机。
        Bomb,         // 普通炸弹。
        JokerBomb     // 王炸。
    };

    // 构造一个默认的牌型分析结果。
    HandInfo();

    // 判断当前分析结果是否为有效牌型。
    bool isValid() const;

    // 当前分析出的牌型种类。
    HandType type;

    // 牌型的主比较点数，用于和其他牌型比大小。
    int mainPoint;

    // 连续牌型的长度，例如顺子的长度、飞机的段数。
    int chainLength;

    // 这手牌包含的总张数。
    int cardCount;
};

#endif // HANDINFO_H
