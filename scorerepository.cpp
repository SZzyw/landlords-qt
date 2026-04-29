#include "scorerepository.h"

#include <QFile>
#include <QIODevice>
#include <QTextStream>
#include <utility>

ScoreRepository::ScoreRepository(QString filePath)
    : filePath(std::move(filePath))
{
}

ScoreSnapshot ScoreRepository::load() const
{
    QFile file(filePath);
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }

    QTextStream in(&file);
    ScoreSnapshot scores;
    in >> scores.userScore >> scores.leftScore >> scores.rightScore;
    scores.valid = in.status() == QTextStream::Ok;
    return scores;
}

void ScoreRepository::save(const ScoreSnapshot &scores) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return;
    }

    QTextStream out(&file);
    out << scores.userScore << '\n'
        << scores.leftScore << '\n'
        << scores.rightScore << '\n';
}
