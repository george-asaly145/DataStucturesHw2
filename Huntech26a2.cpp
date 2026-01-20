// You can edit anything you want in this file.
// However, you need to implement all public Huntech functions, which are provided below as a template.

#include "Huntech26a2.h"

Huntech::Huntech()
    : hunters(), squads_by_aura(), squads_by_id(), hunterIdMap(), squadIdMap() {
}

Huntech::~Huntech() {}

StatusType Huntech::add_squad(int squadId) {
    if (squadId <= 0) {
        return StatusType::INVALID_INPUT;
    }

    // Check if squad already exists
    if (squadIdMap.search(squadId)) {
        return StatusType::FAILURE;
    }

    try {
        // Create new squad
        shared_ptr<Squad> newSquad = make_shared<Squad>(squadId);

        // Insert into hash map
        if (!squadIdMap.insert(squadId, newSquad)) {
            return StatusType::FAILURE;
        }

        // Insert into AVL trees
        squads_by_id.insert(squadId, newSquad);

        AuraKey auraKey = {0, squadId};
        squads_by_aura.insert(auraKey, newSquad);

        return StatusType::SUCCESS;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}


StatusType Huntech::remove_squad(int squadId) {
    if (squadId <= 0) {
        return StatusType::INVALID_INPUT;
    }

    try {
        // Find squad
        shared_ptr<Squad>* squadPtr = squadIdMap.findPtr(squadId);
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

        shared_ptr<Squad>* squadPtr = squadIdMap.findPtr(squadId);
        if (!squadPtr) {
            return StatusType::FAILURE;
        }

        shared_ptr<Squad> squad = *squadPtr;

        AuraKey oldAuraKey = {squad->getTotalAura(), squadId};
        squads_by_aura.remove(oldAuraKey);

        HunterElemInfo hunterInfo(hunterId, nenType, aura, fightsHad);

        int hunterIndex = hunters.makeSet(hunterInfo, SquadRootInfo(squad, 0));

        int positionInSquad = squad->addHunter(hunterIndex, nenType, aura);

        if (positionInSquad > 0) {
            int lastHunterIndex = squad->getHunterAt(positionInSquad - 1);

            auto offsets = hunters.getOffsets(lastHunterIndex);
            NenAbility prevAccumulatedNen =
                offsets.nen + hunters.infoOfElement(lastHunterIndex).nenAbility;

            int head = squad->getHunterAt(0);
            int headRoot = hunters.find(head);
            int C = hunters.infoOfRoot(headRoot).counter;

            hunters.unite(lastHunterIndex, hunterIndex, prevAccumulatedNen, -C);
        }

        hunterIdMap.insert(hunterId, hunterIndex);

        AuraKey newAuraKey = {squad->getTotalAura(), squadId};
        squads_by_aura.insert(newAuraKey, squad);

        return StatusType::SUCCESS;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<int> Huntech::squad_duel(int squadId1, int squadId2) {
 if (squadId1 <= 0 || squadId2 <= 0 || squadId1 == squadId2) {
        return output_t<int>(StatusType::INVALID_INPUT);
    }

    try {
        shared_ptr<Squad>* squad1Ptr = squadIdMap.findPtr(squadId1);
        shared_ptr<Squad>* squad2Ptr = squadIdMap.findPtr(squadId2);

        if (!squad1Ptr || !squad2Ptr) {
            return output_t<int>(StatusType::FAILURE);
        }

        shared_ptr<Squad> squad1 = *squad1Ptr;
        shared_ptr<Squad> squad2 = *squad2Ptr;

        if (squad1->isEmpty() || squad2->isEmpty()) {
            return output_t<int>(StatusType::FAILURE);
        }

        int aura1 = squad1->getExperience() + squad1->getTotalAura();
        int aura2 = squad2->getExperience() + squad2->getTotalAura();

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

        if (!squad1->isEmpty()) {
            int root1 = hunters.find(squad1->getHunterAt(0));
            hunters.infoOfRoot(root1).counter += 1;  // Use counter to track squad fights
        }
        if (!squad2->isEmpty()) {
            int root2 = hunters.find(squad2->getHunterAt(0));
            hunters.infoOfRoot(root2).counter += 1;
        }

        return output_t<int>(result);
    } catch (const std::bad_alloc&) {
        return output_t<int>(StatusType::ALLOCATION_ERROR);
    }
}


output_t<int> Huntech::get_hunter_fights_number(int hunterId) {
    if (hunterId <= 0) {
        return output_t<int>(StatusType::INVALID_INPUT);
    }

    try {
        int hunterIndex;
        if (!hunterIdMap.search(hunterId, &hunterIndex)) {
            return output_t<int>(StatusType::FAILURE);
        }

        auto off = hunters.getOffsets(hunterIndex);
        int totalFights =
            hunters.infoOfElement(hunterIndex).initialFights +
            off.fights +
            hunters.infoOfRoot(off.root).counter;

        return output_t<int>(totalFights);


    } catch (const std::bad_alloc&) {
        return output_t<int>(StatusType::ALLOCATION_ERROR);
    }
}

output_t<int> Huntech::get_squad_experience(int squadId) {
    if (squadId <= 0) {
        return output_t<int>(StatusType::INVALID_INPUT);
    }

    try {
        shared_ptr<Squad>* squadPtr = squadIdMap.findPtr(squadId);
        if (!squadPtr) {
            return output_t<int>(StatusType::FAILURE);
        }

        return output_t<int>((*squadPtr)->getExperience());
    } catch (const std::bad_alloc&) {
        return output_t<int>(StatusType::ALLOCATION_ERROR);
    }
}

output_t<int> Huntech::get_ith_collective_aura_squad(int i) {
    try {
        if (squads_by_aura.isEmpty() || i < 1) {
            return output_t<int>(StatusType::FAILURE);
        }

        shared_ptr<Squad>* squadPtr = squads_by_aura.select(i - 1);

        if (!squadPtr) {
            return output_t<int>(StatusType::FAILURE);
        }

        return output_t<int>((*squadPtr)->getId());
    } catch (const std::bad_alloc&) {
        return output_t<int>(StatusType::ALLOCATION_ERROR);
    }
}

output_t<NenAbility> Huntech::get_partial_nen_ability(int hunterId) {
    if (hunterId <= 0) {
        return output_t<NenAbility>(StatusType::INVALID_INPUT);
    }

    try {
        int hunterIndex;
        if (!hunterIdMap.search(hunterId, &hunterIndex)) {
            return output_t<NenAbility>(StatusType::FAILURE);
        }

        auto off = hunters.getOffsets(hunterIndex);
        shared_ptr<Squad> squad = hunters.infoOfRoot(off.root).squad;

        if (!squad || !squad->isActive()) {
            return output_t<NenAbility>(StatusType::FAILURE);
        }

        NenAbility partialNen = off.nen + hunters.infoOfElement(hunterIndex).nenAbility;

        return output_t<NenAbility>(partialNen);
    } catch (const std::bad_alloc&) {
        return output_t<NenAbility>(StatusType::ALLOCATION_ERROR);
    }
}

StatusType Huntech::force_join(int forcingSquadId, int forcedSquadId) {
if (forcingSquadId <= 0 || forcedSquadId <= 0 ||
        forcingSquadId == forcedSquadId) {
        return StatusType::INVALID_INPUT;
    }

    try {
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

        int forcingPower = forcing->getExperience() + forcing->getTotalAura() +
                          forcing->getTotalNenAbility().getEffectiveNenAbility();
        int forcedPower = forced->getExperience() + forced->getTotalAura() +
                         forced->getTotalNenAbility().getEffectiveNenAbility();

        if (forcingPower <= forcedPower) {
            return StatusType::FAILURE;
        }

        AuraKey forcingAuraKey = {forcing->getTotalAura(), forcingSquadId};
        AuraKey forcedAuraKey = {forced->getTotalAura(), forcedSquadId};
        squads_by_aura.remove(forcingAuraKey);
        squads_by_aura.remove(forcedAuraKey);

        if (!forced->isEmpty()) {
            int lastForcingIndex = forcing->getLastHunter();
            int firstForcedIndex = forced->getHunterAt(0);

            auto forcingOffsets = hunters.getOffsets(lastForcingIndex);
            NenAbility forcingTotalNen = forcingOffsets.nen +
                                        hunters.infoOfElement(lastForcingIndex).nenAbility;

            int rootA = hunters.find(lastForcingIndex);
            int rootB = hunters.find(firstForcedIndex);

            int counterA = hunters.infoOfRoot(rootA).counter;
            int counterB = hunters.infoOfRoot(rootB).counter;

            // preserve forced hunters’ fight history after moving under forcing root
            int fightsOffset = counterB - counterA;

            hunters.unite(lastForcingIndex, firstForcedIndex, forcingTotalNen, fightsOffset);

            int newRoot = hunters.find(lastForcingIndex);
            hunters.infoOfRoot(newRoot).squad = forcing;
            // DO NOT add counters here

            forcing->mergeWith(forced);
        }

        forcing->addExperience(forced->getExperience());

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
