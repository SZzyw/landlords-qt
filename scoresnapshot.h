#ifndef SCORESNAPSHOT_H
#define SCORESNAPSHOT_H

// 文件说明：
// ScoreSnapshot 表示一次积分读写时的三名玩家积分快照。
class ScoreSnapshot
{
public:
    // 构造一个默认的积分快照。
    ScoreSnapshot();

    // 构造一个带初始值的积分快照。
    ScoreSnapshot(int userScore, int leftScore, int rightScore, bool valid);

    // 底部玩家当前积分。
    int userScore;

    // 左侧机器人当前积分。
    int leftScore;

    // 右侧机器人当前积分。
    int rightScore;

    // 这次读取结果是否有效。
    bool valid;
};

#endif // SCORESNAPSHOT_H
