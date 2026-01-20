// #ifndef HUNTER_H_
// #define HUNTER_H_
//
// #include "wet2util.h"
//
// class Hunter {
//     int hunter_id;
//     NenAbility ability;
//     int squadId;
//     int aura;
//     int baseFights;
//     bool alive;
//
// public:
//
//     Hunter(int id, const NenAbility& ab, int aura, int fights)
//         : hunter_id(id), ability(ab), squadId(-1),aura(aura), baseFights(fights), alive(true) {}
//
//     int getId() const { return hunter_id; }
//     NenAbility getAbility() const { return ability; }
//     int getSquadId() const { return squadId; }
//     void setSquadId(int id) {squadId = id;}
//     int getAura() const { return aura; }
//     int getBaseFights() const { return baseFights; }
//     bool isAlive() const { return alive; }
//     void kill() { alive = false; }
//     void addBaseFights(int delta) { baseFights += delta; }
// };
//
// #endif




#ifndef HUNTER_H
#define HUNTER_H

#include "wet2util.h"

// This is the ElemInfo stored in UnionFind for each hunter
struct HunterElemInfo {
    int hunterId;
    NenAbility nenAbility;
    long long aura;
    int initialFights;  // Fights the hunter had when joining

    HunterElemInfo() : hunterId(-1), nenAbility(), aura(0), initialFights(0) {}

    HunterElemInfo(int id, const NenAbility& nen, int a, int fights)
        : hunterId(id), nenAbility(nen), aura(a), initialFights(fights) {}
};

#endif // HUNTER_H
