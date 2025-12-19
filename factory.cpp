#include "factory.h"

std::shared_ptr<NPC> NPCFactory::createNPC(
    NPCType type, const std::string& name, double x, double y) {

    switch (type) {
        case NPCType::KNIGHT: return std::make_shared<Knight>(name, x, y);
        case NPCType::ELF:    return std::make_shared<Elf>(name, x, y);
        case NPCType::DRAGON: return std::make_shared<Dragon>(name, x, y);
    }
    return nullptr;
}
