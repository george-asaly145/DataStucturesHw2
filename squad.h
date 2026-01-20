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

    // Dynamic array to store hunter indices in chronological order
    int* hunters;
    int huntersCount;
    int huntersCapacity;

    void ensureCapacity() {
        if (huntersCount >= huntersCapacity) {
            int newCapacity = (huntersCapacity == 0) ? 4 : huntersCapacity * 2;
            int* newHunters = new int[newCapacity];

            for (int i = 0; i < huntersCount; i++) {
                newHunters[i] = hunters[i];
            }

            delete[] hunters;
            hunters = newHunters;
            huntersCapacity = newCapacity;
        }
    }

public:
    Squad(int id) : squadId(id), experience(0), totalAura(0),
                    totalNenAbility(), active(true),
                    hunters(nullptr), huntersCount(0), huntersCapacity(0) {
    }

    ~Squad() {
        delete[] hunters;
    }

    int getId() const { return squadId; }
    int getExperience() const { return experience; }
    int getTotalAura() const { return totalAura; }
    NenAbility getTotalNenAbility() const { return totalNenAbility; }
    bool isActive() const { return active; }
    bool isEmpty() const { return huntersCount == 0; }
    int getSize() const { return huntersCount; }

    void addExperience(int exp) { experience += exp; }
    void markInactive() { active = false; }

    int addHunter(int hunterIndex, const NenAbility& nen, int aura) {
        ensureCapacity();
        hunters[huntersCount] = hunterIndex;
        totalAura += aura;
        totalNenAbility += nen;
        return huntersCount++;
    }

    int getHunterAt(int position) const {
        if (position < 0 || position >= huntersCount) {
            throw std::out_of_range("Invalid hunter position");
        }
        return hunters[position];
    }

    int getLastHunter() const {
        if (huntersCount == 0) {
            throw std::out_of_range("Squad is empty");
        }
        return hunters[huntersCount - 1];
    }

    void mergeWith(shared_ptr<Squad> other) {
        if (!other) return;

        int needed = huntersCount + other->huntersCount;

        // grow capacity to at least needed, in O(huntersCount) one-time copy
        if (huntersCapacity < needed) {
            int newCapacity = (huntersCapacity == 0) ? 4 : huntersCapacity;
            while (newCapacity < needed) {
                newCapacity *= 2;
            }

            int* newHunters = new int[newCapacity];
            for (int i = 0; i < huntersCount; i++) {
                newHunters[i] = hunters[i];
            }

            delete[] hunters;
            hunters = newHunters;
            huntersCapacity = newCapacity;
        }

        // append other's hunters
        for (int i = 0; i < other->huntersCount; i++) {
            hunters[huntersCount++] = other->hunters[i];
        }

        totalAura += other->totalAura;
        totalNenAbility += other->totalNenAbility;
    }

};

#endif // SQUAD_H