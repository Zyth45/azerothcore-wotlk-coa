/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoADungeonCompletionRules.h"
#include <gtest/gtest.h>

using namespace CoACompletedDungeon;

namespace
{
Enemy Fighting(std::chrono::milliseconds quietFor)
{
    return { .alive = true, .sameMap = true, .hasTarget = true, .evading = false, .quietFor = quietFor };
}
}

TEST(DungeonCompletionRules, BossComingFromAfarHoldsTheCombat)
{
    EXPECT_TRUE(StillFights(Fighting(3s)));
    EXPECT_TRUE(StillFights(Fighting(10s)));
}

// The healer deals and takes no damage; the boss has hit the tank for two minutes, last a second ago.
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

TEST(DungeonCompletionRules, DeadAbsentOrEvadingEnemyDoesNot)
{
    Enemy enemy = Fighting(1s);
    enemy.alive = false;
    EXPECT_FALSE(StillFights(enemy));
    enemy = Fighting(1s);
    enemy.sameMap = false;
    EXPECT_FALSE(StillFights(enemy));
    enemy = Fighting(1s);
    enemy.evading = true;
    EXPECT_FALSE(StillFights(enemy));
}

TEST(DungeonCompletionRules, EndlessChaseEnds)
{
    EXPECT_TRUE(StillFights(Fighting(EnemyQuietTime - 1ms)));
    EXPECT_FALSE(StillFights(Fighting(EnemyQuietTime)));
}

// A held combat is looked at again every QuietTime: that must not pass for a new fight, or a chase would never end.
TEST(DungeonCompletionRules, LookingAgainIsNotANewFight)
{
    EXPECT_FALSE(IsNewFight(QuietTime));
    EXPECT_FALSE(IsNewFight(2 * QuietTime));
    EXPECT_TRUE(IsNewFight(NewFightGap));
}
