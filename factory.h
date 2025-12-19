#ifndef FACTORY_H
#define FACTORY_H

#include "npc.h"
#include <memory>

class NPCFactory {
public:
    static std::shared_ptr<NPC> createNPC(NPCType type,
        const std::string& name, double x, double y);
};

#endif
