#include "threads.h"
#include <random>
#include <thread>
#include <iostream>

void movementThread(Game& game) {
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> move(-1, 1);

    while (game.running) {
        {
            std::unique_lock lock(game.npc_mutex);

            for (auto& npc : game.npcs)
                npc->move(move(gen), move(gen), 100, 100);

            for (size_t i = 0; i < game.npcs.size(); ++i)
                for (size_t j = i + 1; j < game.npcs.size(); ++j)
                    if (game.npcs[i]->isAlive() &&
                        game.npcs[j]->isAlive() &&
                        game.npcs[i]->distanceTo(*game.npcs[j]) <= 2.0) {

                        std::lock_guard lg(game.battle_mutex);
                        game.battles.push({game.npcs[i], game.npcs[j]});
                    }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void battleThread(Game& game) {
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dice(1, 6);

    while (game.running) {
        BattleTask task;
        {
            std::lock_guard lg(game.battle_mutex);
            if (game.battles.empty()) continue;
            task = game.battles.front();
            game.battles.pop();
        }

        std::shared_lock lock(game.npc_mutex);

        if (!task.a->isAlive() || !task.b->isAlive()) continue;

        int attack = dice(gen);
        int defense = dice(gen);

        if (attack > defense) {
            task.b->die();
            std::lock_guard cout_lock(game.cout_mutex);
            std::cout << task.a->getName()
                      << " убил " << task.b->getName() << std::endl;
        }
    }
}

void mapThread(Game& game) {
    while (game.running) {
        {
            std::shared_lock lock(game.npc_mutex);
            std::lock_guard cout_lock(game.cout_mutex);

            std::cout << "\n=== MAP ===\n";
            for (auto& npc : game.npcs)
                if (npc->isAlive())
                    std::cout << npc->getName()
                              << " (" << npc->getX()
                              << "," << npc->getY() << ")\n";
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
