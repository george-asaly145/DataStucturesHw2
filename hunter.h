
#ifndef HUNTER_H
#define HUNTER_H

#include "wet2util.h"

struct HunterElemInfo {
    int hunterId;
    NenAbility nenAbility;
    int aura;
    int initialFights;
    int uf_index;
    HunterElemInfo() : hunterId(-1), nenAbility(), aura(0), initialFights(0) {}

    HunterElemInfo(int id, const NenAbility& nen, int a, int fights)
        : hunterId(id), nenAbility(nen), aura(a), initialFights(fights) {}
};

#endif // HUNTER_H
