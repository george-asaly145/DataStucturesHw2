#ifndef SQUAD_H
#define SQUAD_H

#include "wet2util.h"
#include <memory>

class Squad {
    int squadId;
    int experience;
    int totalAura;
    NenAbility totalNenAbility;
    bool active;

    int firstHunterIndex;
    int lastHunterIndex;
    int rootHunterIndex;
    int huntersCount;
    int fightCount;
    
    NenAbility lastHunterNen;
    int lastHunterFights;

public:
    Squad(int id) : squadId(id), experience(0), totalAura(0),
                    totalNenAbility(), active(true),
                    firstHunterIndex(-1), lastHunterIndex(-1),
                    rootHunterIndex(-1), huntersCount(0), fightCount(0),
                    lastHunterNen(), lastHunterFights(0) {
    }

    int getId() const { return squadId; }
    int getExperience() const { return experience; }
    int getTotalAura() const { return totalAura; }
    NenAbility getTotalNenAbility() const { return totalNenAbility; }
    bool isActive() const { return active; }
    bool isEmpty() const { return huntersCount == 0; }
    int getSize() const { return huntersCount; }

    int getFirstHunterIndex() const { return firstHunterIndex; }
    int getLastHunterIndex() const { return lastHunterIndex; }
    int getRootHunterIndex() const { return rootHunterIndex; }
    int getFightCount() const { return fightCount; }

    void addExperience(int exp) { experience += exp; }
    void markInactive() { active = false; }
    void incrementFightCount() { fightCount++; }
    void setRootHunterIndex(int idx) { rootHunterIndex = idx; }
    
    NenAbility getLastHunterNen() const { return lastHunterNen; }
    int getLastHunterFights() const { return lastHunterFights; }
    void setLastHunterOffsets(const NenAbility& nen, int fights) {
        lastHunterNen = nen;
        lastHunterFights = fights;
    }

    int addHunter(int hunterIndex, const NenAbility& nen, int aura, int* prevLast) {
        *prevLast = lastHunterIndex;

        if (isEmpty()) {
            firstHunterIndex = hunterIndex;
            rootHunterIndex = hunterIndex;
        }
        lastHunterIndex = hunterIndex;
        totalAura += aura;
        totalNenAbility += nen;
        return huntersCount++;
    }

    void absorb(Squad* other) {
        if (!other) return;

        totalAura += other->totalAura;
        totalNenAbility += other->totalNenAbility;
        experience += other->experience;

        if (!other->isEmpty()) {
            if (isEmpty()) {
                firstHunterIndex = other->firstHunterIndex;
            }
            lastHunterIndex = other->lastHunterIndex;
            huntersCount += other->huntersCount;
        }
    }
};

#endif
