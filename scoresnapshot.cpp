#include "scoresnapshot.h"

ScoreSnapshot::ScoreSnapshot()
    : userScore(0)
    , leftScore(0)
    , rightScore(0)
    , valid(false)
{
}

ScoreSnapshot::ScoreSnapshot(int userScore, int leftScore, int rightScore, bool valid)
    : userScore(userScore)
    , leftScore(leftScore)
    , rightScore(rightScore)
    , valid(valid)
{
}
