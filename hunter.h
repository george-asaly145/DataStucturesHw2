#ifndef HUNTER_H_ 
#define HUNTER_H_

#include "wet2util.h"

class Hunter {
    int hunter_id;
    NenAbility ability;
    int squadId;
    int aura;
    int fightsHad;
    bool alive;

public:

    Hunter(int id, const NenAbility& ab, int aura, int fights)
        : hunter_id(id), ability(ab), squadId(-1),aura(aura), fightsHad(fights), alive(true) {}

    int getId() const { return hunter_id; }
    NenAbility getAbility() const { return ability; }
    int getSquadId() const { return squadId; }
    void setSquadId(int id) {squadId = id;}
    int getAura() const { return aura; }
    int getFightsHad() const { return fightsHad; }
    bool isAlive() const { return alive; }
    void kill() { alive = false; }
    void addFights(int delta) { fightsHad += delta; }
};

#endif