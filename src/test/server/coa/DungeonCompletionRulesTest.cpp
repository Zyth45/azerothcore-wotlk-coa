/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoADungeonCompletionRules.h"
#include <gtest/gtest.h>

using namespace CoACompletedDungeon;

namespace
{
Enemy Fighting(std::chrono::milliseconds quietFor)
{
    return { .alive = true, .hasTarget = true, .givenUp = false, .quietFor = quietFor };
}
}

TEST(DungeonCompletionRules, BossComingFromAfarHoldsTheCombat)
{
    EXPECT_TRUE(StillFights(Fighting(3s)));
    EXPECT_TRUE(StillFights(Fighting(10s)));
}

TEST(DungeonCompletionRules, BossHittingTheTankHoldsTheHealersCombat)
{
    for (std::chrono::milliseconds fight = 0s; fight <= 120s; fight += QuietTime)
        EXPECT_TRUE(StillFights(Fighting(1s))) << fight.count();
}

TEST(DungeonCompletionRules, CreatureThatStoppedAttackingDoesNot)
{
    Enemy golem = Fighting(3s);
    golem.hasTarget = false;
    EXPECT_FALSE(StillFights(golem));
}

TEST(DungeonCompletionRules, DeadOrEvadingEnemyDoesNot)
{
    Enemy enemy = Fighting(1s);
    enemy.alive = false;
    EXPECT_FALSE(StillFights(enemy));
    enemy = Fighting(1s);
    enemy.givenUp = true;
    EXPECT_FALSE(StillFights(enemy));
}

TEST(DungeonCompletionRules, EndlessChaseEnds)
{
    EXPECT_TRUE(StillFights(Fighting(EnemyQuietTime - 1ms)));
    EXPECT_FALSE(StillFights(Fighting(EnemyQuietTime)));
}

TEST(DungeonCompletionRules, LookingAgainAtAnEndlessChaseIsNotANewFight)
{
    EXPECT_FALSE(IsNewFight(QuietTime));
    EXPECT_FALSE(IsNewFight(2 * QuietTime));
    EXPECT_TRUE(IsNewFight(NewFightGap));
}
