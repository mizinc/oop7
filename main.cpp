#include "factory.h"
#include "threads.h"
#include <thread>
#include <cstdlib>
#include <ctime>
#include <iostream>

int main() {
    srand(time(nullptr));
    Game game;

    for (int i = 0; i < 50; ++i) {
        game.npcs.push_back(
            NPCFactory::createNPC(
                static_cast<NPCType>(i % 3),
                "NPC_" + std::to_string(i),
                rand() % 100,
                rand() % 100
            )
        );
    }

    std::thread t1(movementThread, std::ref(game));
    std::thread t2(battleThread, std::ref(game));
    std::thread t3(mapThread, std::ref(game));

    std::this_thread::sleep_for(std::chrono::seconds(30));
    game.running = false;

    t1.join();
    t2.join();
    t3.join();

    std::cout << "\n=== ВЫЖИВШИЕ ===\n";
    for (auto& npc : game.npcs)
        if (npc->isAlive())
            std::cout << npc->getName() << std::endl;
}
