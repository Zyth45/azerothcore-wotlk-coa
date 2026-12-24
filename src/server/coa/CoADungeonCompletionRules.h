#ifndef COA_DUNGEON_COMPLETION_RULES_H
#define COA_DUNGEON_COMPLETION_RULES_H

#include <chrono>

// When the combat of a player in a completed dungeon is over (CoADungeonCompletion.cpp). Rules only, no game state.
namespace CoACompletedDungeon
{
using namespace std::chrono_literals;

// A player who neither dealt nor took damage for this long is out of combat, unless an enemy still fights.
constexpr std::chrono::milliseconds QuietTime = 3s;
// An enemy that fights nobody for this long, only chasing, does not hold the combat any more.
constexpr std::chrono::milliseconds EnemyQuietTime = 30s;
// An enemy not looked at for this long starts a new fight: its earlier one does not count.
constexpr std::chrono::milliseconds NewFightGap = 10s;

// One enemy the player, or a pet, is in combat with.
struct Enemy
{
    bool alive = false;
    bool sameMap = false;
    bool hasTarget = false;     // a creature that stopped attacking has none
    bool evading = false;       // walking home, or unable to reach its target
    std::chrono::milliseconds quietFor{};  // since it last dealt or took damage, with anyone
};

constexpr bool StillFights(Enemy const& enemy)
{
    return enemy.alive && enemy.sameMap && enemy.hasTarget && !enemy.evading && enemy.quietFor < EnemyQuietTime;
}

constexpr bool IsNewFight(std::chrono::milliseconds sinceLastSeen)
{
    return sinceLastSeen >= NewFightGap;
}
}

#endif
