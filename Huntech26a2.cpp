// You can edit anything you want in this file.
// However, you need to implement all public Huntech functions, which are provided below as a template.

#include "Huntech26a2.h"

Huntech::Huntech()
    : hunters(), squads_by_aura(), squads_by_id(), hunterIdMap(), squadIdMap() {
}

Huntech::~Huntech() = default;

// WORST O(log k) - Use AVL for lookup
StatusType Huntech::add_squad(int squadId) {
    if (squadId <= 0) {
        return StatusType::INVALID_INPUT;
    }

    // Use AVL for WORST-CASE O(log k) lookup
    if (squads_by_id.find(squadId) != nullptr) {
        return StatusType::FAILURE;
    }

    try {
        shared_ptr<Squad> newSquad = make_shared<Squad>(squadId);

        // Insert into AVL trees
        squads_by_id.insert(squadId, newSquad);

        AuraKey auraKey = {0, squadId};
        squads_by_aura.insert(auraKey, newSquad);

        // Keep hash for amortized functions
        squadIdMap.insert(squadId, newSquad);

        return StatusType::SUCCESS;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

// WORST O(log k) - Use AVL for lookup
StatusType Huntech::remove_squad(int squadId) {
    if (squadId <= 0) {
        return StatusType::INVALID_INPUT;
    }

    try {
        // Use AVL for WORST-CASE O(log k) lookup
        shared_ptr<Squad>* squadPtr = squads_by_id.find(squadId);
        if (!squadPtr) {
            return StatusType::FAILURE;
        }

        shared_ptr<Squad> squad = *squadPtr;

        AuraKey oldAuraKey = {squad->getTotalAura(), squadId};
        squads_by_aura.remove(oldAuraKey);

        squads_by_id.remove(squadId);
        squadIdMap.remove(squadId);

        squad->markInactive();

        return StatusType::SUCCESS;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

// AMORTIZED O(log k) - Hash lookup is fine
StatusType Huntech::add_hunter(int hunterId,
                               int squadId,
                               const NenAbility &nenType,
                               int aura,
                               int fightsHad)
{
    if (hunterId <= 0 || squadId <= 0 || !nenType.isValid() ||
        aura < 0 || fightsHad < 0) {
        return StatusType::INVALID_INPUT;
    }

    try {
        if (hunterIdMap.search(hunterId)) {
            return StatusType::FAILURE;
        }

        // Hash lookup OK for amortized
        shared_ptr<Squad>* squadPtr = squadIdMap.findPtr(squadId);
        if (!squadPtr) {
            return StatusType::FAILURE;
        }

        shared_ptr<Squad> squad = *squadPtr;

        AuraKey oldAuraKey = {squad->getTotalAura(), squadId};
        squads_by_aura.remove(oldAuraKey);

        HunterElemInfo hunterInfo(hunterId, nenType, aura, fightsHad);
        int hunterIndex = hunters.makeSet(hunterInfo, SquadRootInfo(squad));

        // Add hunter to squad - get previous last hunter
        int prevLast;
        int positionInSquad = squad->addHunter(hunterIndex, nenType, aura, &prevLast);

        // If not the first hunter, unite with previous
        if (prevLast >= 0) {
            auto offsets = hunters.getOffsets(prevLast);
            NenAbility prevAccumulatedNen =
                offsets.nen + hunters.infoOfElement(prevLast).nenAbility;

            // Fights offset: new hunter starts with current squad's fight count
            // So they don't get credit for fights before they joined
            int fightsOffset = -squad->getFightCount();

            hunters.unite(prevLast, hunterIndex, prevAccumulatedNen, fightsOffset);
        }

        hunterIdMap.insert(hunterId, hunterIndex);

        AuraKey newAuraKey = {squad->getTotalAura(), squadId};
        squads_by_aura.insert(newAuraKey, squad);

        return StatusType::SUCCESS;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

// WORST O(log k) - Use AVL for lookup, NO Union-Find operations!
output_t<int> Huntech::squad_duel(int squadId1, int squadId2) {
    if (squadId1 <= 0 || squadId2 <= 0 || squadId1 == squadId2) {
        return StatusType::INVALID_INPUT;
    }

    try {
        // Use AVL for WORST-CASE O(log k)
        shared_ptr<Squad>* squad1Ptr = squads_by_id.find(squadId1);
        shared_ptr<Squad>* squad2Ptr = squads_by_id.find(squadId2);

        if (!squad1Ptr || !squad2Ptr) {
            return StatusType::FAILURE;
        }

        shared_ptr<Squad> squad1 = *squad1Ptr;
        shared_ptr<Squad> squad2 = *squad2Ptr;

        if (squad1->isEmpty() || squad2->isEmpty()) {
            return StatusType::FAILURE;
        }

        long long aura1 = squad1->getExperience() + squad1->getTotalAura();
        long long aura2 = squad2->getExperience() + squad2->getTotalAura();

        int result = 0;
        int expGain1 = 0, expGain2 = 0;

        if (aura1 > aura2) {
            result = 1;
            expGain1 = 3;
        } else if (aura2 > aura1) {
            result = 3;
            expGain2 = 3;
        } else {
            NenAbility nen1 = squad1->getTotalNenAbility();
            NenAbility nen2 = squad2->getTotalNenAbility();

            if (nen1 > nen2) {
                result = 2;
                expGain1 = 3;
            } else if (nen2 > nen1) {
                result = 4;
                expGain2 = 3;
            } else {
                result = 0;
                expGain1 = 1;
                expGain2 = 1;
            }
        }

        squad1->addExperience(expGain1);
        squad2->addExperience(expGain2);

        // Increment fight count directly in Squad - O(1)!
        // No Union-Find operations needed for WORST O(log k)
        squad1->incrementFightCount();
        squad2->incrementFightCount();

        return result;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

// AMORTIZED O(log* n)
output_t<int> Huntech::get_hunter_fights_number(int hunterId) {
    if (hunterId <= 0) {
        return StatusType::INVALID_INPUT;
    }

    try {
        int hunterIndex;
        if (!hunterIdMap.search(hunterId, &hunterIndex)) {
            return StatusType::FAILURE;
        }

        auto off = hunters.getOffsets(hunterIndex);  // O(log* n) amortized
        shared_ptr<Squad> squad = hunters.infoOfRoot(off.root).squad;

        // Use Squad's fightCount instead of UF counter
        int totalFights =
            hunters.infoOfElement(hunterIndex).initialFights +
            off.fights +
            squad->getFightCount();

        return totalFights;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

// WORST O(log k) - Use AVL for lookup
output_t<int> Huntech::get_squad_experience(int squadId) {
    if (squadId <= 0) {
        return StatusType::INVALID_INPUT;
    }

    try {
        // Use AVL for WORST-CASE O(log k)
        shared_ptr<Squad>* squadPtr = squads_by_id.find(squadId);
        if (!squadPtr) {
            return StatusType::FAILURE;
        }

        return (*squadPtr)->getExperience();
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

// WORST O(log k) - Already uses AVL
output_t<int> Huntech::get_ith_collective_aura_squad(int i) {
    try {
        if (i < 1 || squads_by_aura.isEmpty() || i > squads_by_aura.getSize()) {
            return output_t<int>(StatusType::FAILURE);
        }

        shared_ptr<Squad>* squadPtr = squads_by_aura.select(i - 1); // i=1 => smallest
        if (!squadPtr) return output_t<int>(StatusType::FAILURE);

        return output_t<int>((*squadPtr)->getId());
    } catch (const std::bad_alloc&) {
        return output_t<int>(StatusType::ALLOCATION_ERROR);
    }
}

// AMORTIZED O(log* n)
output_t<NenAbility> Huntech::get_partial_nen_ability(int hunterId) {
    if (hunterId <= 0) {
        return StatusType::INVALID_INPUT;
    }

    try {
        int hunterIndex;
        if (!hunterIdMap.search(hunterId, &hunterIndex)) {
            return StatusType::FAILURE;
        }

        auto off = hunters.getOffsets(hunterIndex);  // O(log* n) amortized
        shared_ptr<Squad> squad = hunters.infoOfRoot(off.root).squad;

        if (!squad || !squad->isActive()) {
            return StatusType::FAILURE;
        }

        // Partial nen = offset to root + hunter's own nen
        NenAbility partialNen = off.nen + hunters.infoOfElement(hunterIndex).nenAbility;

        return partialNen;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

// AMORTIZED O(log* n + log k)
StatusType Huntech::force_join(int forcingSquadId, int forcedSquadId) {
    if (forcingSquadId <= 0 || forcedSquadId <= 0 ||
        forcingSquadId == forcedSquadId) {
        return StatusType::INVALID_INPUT;
    }

    try {
        // Hash lookup OK for amortized
        shared_ptr<Squad>* forcingPtr = squadIdMap.findPtr(forcingSquadId);
        shared_ptr<Squad>* forcedPtr = squadIdMap.findPtr(forcedSquadId);

        if (!forcingPtr || !forcedPtr) {
            return StatusType::FAILURE;
        }

        shared_ptr<Squad> forcing = *forcingPtr;
        shared_ptr<Squad> forced = *forcedPtr;

        if (forcing->isEmpty()) {
            return StatusType::FAILURE;
        }

        long long forcingPower = forcing->getExperience() + forcing->getTotalAura() +
                          forcing->getTotalNenAbility().getEffectiveNenAbility();
        long long forcedPower = forced->getExperience() + forced->getTotalAura() +
                         forced->getTotalNenAbility().getEffectiveNenAbility();

        if (forcingPower <= forcedPower) {
            return StatusType::FAILURE;
        }

        AuraKey forcingAuraKey = {forcing->getTotalAura(), forcingSquadId};
        AuraKey forcedAuraKey = {forced->getTotalAura(), forcedSquadId};
        squads_by_aura.remove(forcingAuraKey);
        squads_by_aura.remove(forcedAuraKey);

        if (!forced->isEmpty()) {
            int lastForcingIndex = forcing->getLastHunterIndex();
            int firstForcedIndex = forced->getFirstHunterIndex();

            auto forcingOffsets = hunters.getOffsets(lastForcingIndex);
            NenAbility forcingTotalNen = forcingOffsets.nen +
                                        hunters.infoOfElement(lastForcingIndex).nenAbility;

            // Use Squad's fightCount instead of UF counter
            int fightsOffset = forced->getFightCount() - forcing->getFightCount();

            hunters.unite(lastForcingIndex, firstForcedIndex, forcingTotalNen, fightsOffset);

            int newRoot = hunters.find(lastForcingIndex);
            hunters.infoOfRoot(newRoot).squad = forcing;

            // Absorb squad stats - O(1)
            forcing->absorb(forced.get());
        } else {
            // If forced is empty, just add experience
            forcing->addExperience(forced->getExperience());
        }

        squads_by_id.remove(forcedSquadId);
        squadIdMap.remove(forcedSquadId);

        forced->markInactive();

        AuraKey newAuraKey = {forcing->getTotalAura(), forcingSquadId};
        squads_by_aura.insert(newAuraKey, forcing);

        return StatusType::SUCCESS;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}
