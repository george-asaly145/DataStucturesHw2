#ifndef SQUAD_H
#define SQUAD_H

#include "wet2util.h"
#include <memory>

class Squad {
    int squadId;
    int experience;
    long long totalAura;
    NenAbility totalNenAbility;
    bool active;

    // Track first and last hunter indices instead of full array
    int firstHunterIndex;  // -1 if empty
    int lastHunterIndex;   // -1 if empty
    int huntersCount;
    int fightCount;        // For squad_duel - tracks squad's total fights

public:
    Squad(int id) : squadId(id), experience(0), totalAura(0),
                    totalNenAbility(), active(true),
                    firstHunterIndex(-1), lastHunterIndex(-1),
                    huntersCount(0), fightCount(0) {
    }

    // No destructor needed - no dynamic allocation

    // Getters
    int getId() const { return squadId; }
    int getExperience() const { return experience; }
    long long getTotalAura() const { return totalAura; }
    NenAbility getTotalNenAbility() const { return totalNenAbility; }
    bool isActive() const { return active; }
    bool isEmpty() const { return huntersCount == 0; }
    int getSize() const { return huntersCount; }

    int getFirstHunterIndex() const { return firstHunterIndex; }
    int getLastHunterIndex() const { return lastHunterIndex; }
    int getFightCount() const { return fightCount; }

    // Setters
    void addExperience(int exp) { experience += exp; }
    void markInactive() { active = false; }
    void incrementFightCount() { fightCount++; }

    // Add hunter to squad
    // Returns the position (0-indexed) of the new hunter
    // Sets *prevLast to the previous last hunter index (-1 if squad was empty)
    int addHunter(int hunterIndex, const NenAbility& nen, long long aura, int* prevLast) {
        *prevLast = lastHunterIndex;  // -1 if empty

        if (isEmpty()) {
            firstHunterIndex = hunterIndex;
        }
        lastHunterIndex = hunterIndex;
        totalAura += aura;
        totalNenAbility += nen;
        return huntersCount++;
    }

    // Absorb another squad's stats and hunters (O(1))
    // Used in force_join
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
        // Note: fightCount stays as is - difference is handled via UF offset
    }
};

#endif // SQUAD_H
