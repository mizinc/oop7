#include "npc.h"
#include "visitor.h"
#include <cmath>
#include <algorithm>

NPC::NPC(const std::string& name, double x, double y)
    : name(name), x(x), y(y), alive(true) {}

std::string NPC::getName() const { return name; }
NPCType NPC::getType() const { return type; }
double NPC::getX() const { return x; }
double NPC::getY() const { return y; }
bool NPC::isAlive() const { return alive; }

void NPC::die() { alive = false; }

double NPC::distanceTo(const NPC& other) const {
    return std::sqrt((x - other.x)*(x - other.x) + (y - other.y)*(y - other.y));
}

void NPC::move(int dx, int dy, int maxX, int maxY) {
    if (!alive) return;
    x = std::clamp(x + dx, 0.0, (double)maxX);
    y = std::clamp(y + dy, 0.0, (double)maxY);
}

void NPC::save(std::ofstream& file) const {
    file << static_cast<int>(type) << " " << name << " " << x << " " << y << "\n";
}

// Knight
Knight::Knight(const std::string& name, double x, double y)
    : NPC(name, x, y) { type = NPCType::KNIGHT; }

std::string Knight::getTypeString() const { return "Knight"; }
bool Knight::canKill(NPC* other) { return other->getType() == NPCType::DRAGON; }
void Knight::accept(Visitor& visitor) { visitor.visit(this); }

// Elf
Elf::Elf(const std::string& name, double x, double y)
    : NPC(name, x, y) { type = NPCType::ELF; }

std::string Elf::getTypeString() const { return "Elf"; }
bool Elf::canKill(NPC* other) { return other->getType() == NPCType::KNIGHT; }
void Elf::accept(Visitor& visitor) { visitor.visit(this); }

// Dragon
Dragon::Dragon(const std::string& name, double x, double y)
    : NPC(name, x, y) { type = NPCType::DRAGON; }

std::string Dragon::getTypeString() const { return "Dragon"; }
bool Dragon::canKill(NPC* other) { return true; }
void Dragon::accept(Visitor& visitor) { visitor.visit(this); }
