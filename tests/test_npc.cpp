#include <gtest/gtest.h>
#include "npc.h"
#include "factory.h"
#include "game.h"

// ---------- NPC creation ----------

TEST(NPCTest, KnightCreation) {
    Knight k("Arthur", 10, 20);
    EXPECT_EQ(k.getName(), "Arthur");
    EXPECT_EQ(k.getType(), NPCType::KNIGHT);
    EXPECT_TRUE(k.isAlive());
}

TEST(NPCTest, ElfCreation) {
    Elf e("Legolas", 5, 5);
    EXPECT_EQ(e.getType(), NPCType::ELF);
}

TEST(NPCTest, DragonCreation) {
    Dragon d("Smaug", 0, 0);
    EXPECT_EQ(d.getType(), NPCType::DRAGON);
}

// ---------- Factory ----------

TEST(FactoryTest, CreateNPC) {
    auto npc = NPCFactory::createNPC(NPCType::KNIGHT, "Test", 1, 1);
    ASSERT_NE(npc, nullptr);
    EXPECT_EQ(npc->getType(), NPCType::KNIGHT);
}

// ---------- Movement ----------

TEST(MovementTest, NPCMovesInsideBounds) {
    Knight k("Mover", 50, 50);
    k.move(10, -10, 100, 100);

    EXPECT_GE(k.getX(), 0);
    EXPECT_LE(k.getX(), 100);
    EXPECT_GE(k.getY(), 0);
    EXPECT_LE(k.getY(), 100);
}

TEST(MovementTest, NPCDoesNotLeaveMap) {
    Knight k("Edge", 0, 0);
    k.move(-10, -10, 100, 100);

    EXPECT_EQ(k.getX(), 0);
    EXPECT_EQ(k.getY(), 0);
}

// ---------- Distance ----------

TEST(NPCTest, DistanceCalculation) {
    Knight a("A", 0, 0);
    Knight b("B", 3, 4);

    EXPECT_DOUBLE_EQ(a.distanceTo(b), 5.0);
}

// ---------- Battle logic ----------

TEST(BattleTest, CanKillRules) {
    Knight knight("K", 0, 0);
    Dragon dragon("D", 1, 1);
    Elf elf("E", 2, 2);

    EXPECT_TRUE(knight.canKill(&dragon));
    EXPECT_FALSE(knight.canKill(&elf));

    EXPECT_TRUE(elf.canKill(&knight));
    EXPECT_TRUE(dragon.canKill(&knight));
    EXPECT_TRUE(dragon.canKill(&elf));
}

TEST(BattleTest, NPCDies) {
    Knight k("Victim", 0, 0);
    EXPECT_TRUE(k.isAlive());
    k.die();
    EXPECT_FALSE(k.isAlive());
}

// ---------- Game container ----------

TEST(GameTest, AddNPCsToGame) {
    Game game;
    game.npcs.push_back(
        NPCFactory::createNPC(NPCType::ELF, "TestElf", 10, 10)
    );

    ASSERT_EQ(game.npcs.size(), 1);
    EXPECT_TRUE(game.npcs[0]->isAlive());
}

// ---------- Battle task ----------

TEST(GameTest, BattleQueueWorks) {
    Game game;

    auto a = NPCFactory::createNPC(NPCType::KNIGHT, "A", 0, 0);
    auto b = NPCFactory::createNPC(NPCType::DRAGON, "B", 1, 1);

    game.battles.push({a, b});
    EXPECT_FALSE(game.battles.empty());

    auto task = game.battles.front();
    EXPECT_EQ(task.a->getName(), "A");
    EXPECT_EQ(task.b->getName(), "B");
}
