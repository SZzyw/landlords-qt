#ifndef SCORESNAPSHOT_H
#define SCORESNAPSHOT_H

// 这个文件定义积分快照结构。
// 它用于在内存里承载一次积分读写结果。
class ScoreSnapshot
{
public:
    // 构造一个默认积分快照。
    ScoreSnapshot();

    // 构造一个带初始值的积分快照。
    ScoreSnapshot(int userScore, int leftScore, int rightScore, bool valid);

    // 底部真人玩家当前积分。
    int userScore;

    // 左侧机器人当前积分。
    int leftScore;

    // 右侧机器人当前积分。
    int rightScore;

    // 这次读取得到的数据是否有效。
    bool valid;
};

#endif // SCORESNAPSHOT_H
