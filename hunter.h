#define HUNTER_H_

#include "wet2util.h"

class Hunter {
private:
    int hunter_id;
    NenAbility ability;
    int squadId;
    int aura;
    int fightsHad;

public:

    Hunter(int id, const NenAbility& ab, int aura, int fights)
        : hunter_id(id), ability(ab), aura(aura), fightsHad(fights) {}

    int getId() const { return hunter_id; }
    NenAbility getAbility() const { return ability; }
    int getAura() const { return aura; }
    int getFightsHad() const { return fightsHad; }

    void addFights(int delta) { fightsHad += delta; }
};

