#ifndef PLAYER_H
#define PLAYER_H

#include "cards.h"

#include <QObject>

// 文件说明：
// Player 是所有玩家类型的公共基类，保存身份、性别、积分和手牌数据。
class Player : public QObject
{
    Q_OBJECT

public:
    // 玩家身份。
    enum Role {
        Lord,   // 地主
        Farmer  // 农民
    };

    // 玩家性别，用于切换头像资源。
    enum Sex {
        Man,    // 男
        Woman   // 女
    };

    // 构造一个玩家对象。
    explicit Player(QObject *parent = nullptr);

    // 读取玩家当前身份。
    Role getRole() const;

    // 设置玩家当前身份。
    void setRole(Role newRole);

    // 读取玩家当前性别。
    Sex getSex() const;

    // 设置玩家当前性别。
    void setSex(Sex newSex);

    // 读取玩家当前积分。
    int getScore() const;

    // 设置玩家当前积分。
    void setScore(int newScore);

    // 收到一张发到自己手里的牌。
    void storeDispatchCard(const Card &card);

    // 收到一组发到自己手里的牌，例如三张底牌。
    void storeDispatchCard(const Cards &cards);

    // 读取当前玩家的全部手牌。
    const Cards &getCards() const;

    // 清空当前玩家的手牌。
    void clear();

    // 从手牌中移除已经打出去的牌。
    void PlayHand(const Cards &cards);

private:
    // 当前玩家的身份。
    Role role;

    // 当前玩家的性别。
    Sex sex;

    // 当前玩家的累计积分。
    int score;

    // 当前玩家手里的牌。
    Cards cards;
};

#endif // PLAYER_H
