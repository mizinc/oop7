#ifndef GAME_H
#define GAME_H

#include "npc.h"
#include <vector>
#include <queue>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <atomic>

struct BattleTask {
    std::shared_ptr<NPC> a;
    std::shared_ptr<NPC> b;
};

struct Game {
    std::vector<std::shared_ptr<NPC>> npcs;
    std::queue<BattleTask> battles;

    std::shared_mutex npc_mutex;
    std::mutex battle_mutex;
    std::mutex cout_mutex;

    std::atomic<bool> running{true};
};

#endif
