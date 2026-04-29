#ifndef SCOREREPOSITORY_H
#define SCOREREPOSITORY_H

#include "scoresnapshot.h"

#include <QString>

// 文件说明：
// ScoreRepository 负责把积分数据保存到本地文本文件，并在启动时读回。
class ScoreRepository
{
public:
    // 构造积分仓库。
    // filePath：积分文件路径，默认是项目目录下的 score.txt。
    explicit ScoreRepository(QString filePath = QStringLiteral("score.txt"));

    // 从文件中读取积分快照。
    ScoreSnapshot load() const;

    // 把积分快照写入文件。
    void save(const ScoreSnapshot &scores) const;

private:
    // 积分文件的保存路径。
    QString filePath;
};

#endif // SCOREREPOSITORY_H
