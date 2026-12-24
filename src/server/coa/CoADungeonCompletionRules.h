#ifndef COA_DUNGEON_COMPLETION_RULES_H
#define COA_DUNGEON_COMPLETION_RULES_H

#include <chrono>
namespace CoACompletedDungeon
{
using namespace std::chrono_literals;
constexpr std::chrono::milliseconds QuietTime = 3s;
constexpr std::chrono::milliseconds EnemyQuietTime = 30s;
constexpr std::chrono::milliseconds NewFightGap = 10s;
struct Enemy
{
    bool alive = false;
    bool hasTarget = false;
    bool givenUp = false;
    std::chrono::milliseconds quietFor{};
};

constexpr bool StillFights(Enemy const& enemy)
{
    return enemy.alive && enemy.hasTarget && !enemy.givenUp && enemy.quietFor < EnemyQuietTime;
}

constexpr bool IsNewFight(std::chrono::milliseconds sinceLastSeen)
{
    return sinceLastSeen >= NewFightGap;
}
}

#endif
