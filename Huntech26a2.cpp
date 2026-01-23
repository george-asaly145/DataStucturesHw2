#include "Huntech26a2.h"

Huntech::Huntech()
    : hunters(), squads_by_aura(), squads_by_id(), hunterIdMap() {}

Huntech::~Huntech() = default;

StatusType Huntech::add_squad(int squadId) {
    if (squadId <= 0) return StatusType::INVALID_INPUT;
    if (squads_by_id.find(squadId) != nullptr) return StatusType::FAILURE;

    try {
        shared_ptr<Squad> newSquad = make_shared<Squad>(squadId);

        squads_by_id.insert(squadId, newSquad);

        AuraKey auraKey = { newSquad->getTotalAura(), squadId };
        squads_by_aura.insert(auraKey, newSquad);


        return StatusType::SUCCESS;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

StatusType Huntech::remove_squad(int squadId) {
    if (squadId <= 0) return StatusType::INVALID_INPUT;

    try {
        shared_ptr<Squad>* squadPtr = squads_by_id.find(squadId);
        if (!squadPtr) return StatusType::FAILURE;

        shared_ptr<Squad> squad = *squadPtr;

        AuraKey oldAuraKey = { squad->getTotalAura(), squadId };
        squads_by_aura.remove(oldAuraKey);

        squads_by_id.remove(squadId);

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
    if (hunterId <= 0 || squadId <= 0 || aura < 0 || fightsHad < 0 || !nenType.isValid()) {
        return StatusType::INVALID_INPUT;
    }

    try {
        if (hunterIdMap.search(hunterId)) return StatusType::FAILURE;

        shared_ptr<Squad>* squadPtr = squads_by_id.find(squadId);
        if (!squadPtr) return StatusType::FAILURE;
        shared_ptr<Squad> squad = *squadPtr;

        AuraKey oldAuraKey = { squad->getTotalAura(), squadId };
        squads_by_aura.remove(oldAuraKey);

        shared_ptr<HunterElemInfo> hunterInfo =
            make_shared<HunterElemInfo>(hunterId, nenType, aura, fightsHad);

        int hunterIndex = hunters.makeSet(hunterInfo, SquadRootInfo(squad));
        hunterInfo->uf_index = hunterIndex;

        int prevLast = -1;
        squad->addHunter(hunterIndex, nenType, aura, &prevLast);

        if (prevLast >= 0) {
            int knownRoot = squad->getRootHunterIndex();
            NenAbility prevNen = squad->getLastHunterNen();
            int prevFights = squad->getLastHunterFights();
            
            auto offsets = hunters.getOffsets_add_hunter(knownRoot, prevNen, prevFights);
            NenAbility prevAccumulatedNen =
                offsets.nen + hunters.infoOfElement(prevLast)->nenAbility;

            hunters.setParentChain(hunterIndex, prevLast, knownRoot,
                                   prevAccumulatedNen, -squad->getFightCount(),
                                   offsets.nen, offsets.fights);
            
            NenAbility newNen = prevNen + hunters.infoOfElement(prevLast)->nenAbility;
            int newFights = prevFights + (-squad->getFightCount() - offsets.fights);
            squad->setLastHunterOffsets(newNen, newFights);
        }

        hunterIdMap.insert(hunterId, hunterInfo);

        AuraKey newAuraKey = { squad->getTotalAura(), squadId };
        squads_by_aura.insert(newAuraKey, squad);

        return StatusType::SUCCESS;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<int> Huntech::squad_duel(int squadId1, int squadId2) {
    if (squadId1 <= 0 || squadId2 <= 0 || squadId1 == squadId2) {
        return StatusType::INVALID_INPUT;
    }

    try {
        shared_ptr<Squad>* squad1Ptr = squads_by_id.find(squadId1);
        shared_ptr<Squad>* squad2Ptr = squads_by_id.find(squadId2);
        if (!squad1Ptr || !squad2Ptr) return StatusType::FAILURE;

        shared_ptr<Squad> squad1 = *squad1Ptr;
        shared_ptr<Squad> squad2 = *squad2Ptr;

        if (squad1->isEmpty() || squad2->isEmpty()) return StatusType::FAILURE;

        int aura1 = squad1->getExperience() + squad1->getTotalAura();
        int aura2 = squad2->getExperience() + squad2->getTotalAura();

        int result = 0;
        int expGain1 = 0, expGain2 = 0;

        if (aura1 > aura2) {
            result = 1; expGain1 = 3;
        } else if (aura2 > aura1) {
            result = 3; expGain2 = 3;
        } else {
            NenAbility nen1 = squad1->getTotalNenAbility();
            NenAbility nen2 = squad2->getTotalNenAbility();

            if (nen1 > nen2) { result = 2; expGain1 = 3; }
            else if (nen2 > nen1) { result = 4; expGain2 = 3; }
            else { result = 0; expGain1 = 1; expGain2 = 1; }
        }

        squad1->addExperience(expGain1);
        squad2->addExperience(expGain2);
        squad1->incrementFightCount();
        squad2->incrementFightCount();

        return result;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<int> Huntech::get_hunter_fights_number(int hunterId) {
    if (hunterId <= 0) return StatusType::INVALID_INPUT;

    try {
        shared_ptr<HunterElemInfo> hunterInfo;
        if (!hunterIdMap.search(hunterId, &hunterInfo)) return StatusType::FAILURE;

        int idx = hunterInfo->uf_index;

        auto off = hunters.getOffsets(idx);
        shared_ptr<Squad> squad = hunters.infoOfRoot(off.root).squad;

        int totalFights =
            hunterInfo->initialFights +
            off.fights +
            squad->getFightCount();

        return totalFights;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<int> Huntech::get_squad_experience(int squadId) {
    if (squadId <= 0) return StatusType::INVALID_INPUT;

    try {
        shared_ptr<Squad>* squadPtr = squads_by_id.find(squadId);
        if (!squadPtr) return StatusType::FAILURE;
        return (*squadPtr)->getExperience();
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<int> Huntech::get_ith_collective_aura_squad(int i) {
    try {
        if (i < 1 || squads_by_aura.isEmpty() || i > squads_by_aura.getSize()) {
            return StatusType::FAILURE;
        }

        shared_ptr<Squad>* squadPtr = squads_by_aura.select(i - 1);
        if (!squadPtr) return StatusType::FAILURE;

        return (*squadPtr)->getId();
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}

output_t<NenAbility> Huntech::get_partial_nen_ability(int hunterId) {
    if (hunterId <= 0) return StatusType::INVALID_INPUT;

    try {
        shared_ptr<HunterElemInfo> hunterInfo;
        if (!hunterIdMap.search(hunterId, &hunterInfo)) return StatusType::FAILURE;

        int idx = hunterInfo->uf_index;
        auto off = hunters.getOffsets(idx);

        shared_ptr<Squad> squad = hunters.infoOfRoot(off.root).squad;
        if (!squad || !squad->isActive()) {
            return StatusType::FAILURE;
        }

        NenAbility partialNen = off.nen + hunterInfo->nenAbility;
        return partialNen;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }

}

StatusType Huntech::force_join(int forcingSquadId, int forcedSquadId) {
    if (forcingSquadId <= 0 || forcedSquadId <= 0 || forcingSquadId == forcedSquadId) {
        return StatusType::INVALID_INPUT;
    }

    try {
        shared_ptr<Squad>* forcingPtr = squads_by_id.find(forcingSquadId);
        shared_ptr<Squad>* forcedPtr  = squads_by_id.find(forcedSquadId);
        if (!forcingPtr || !forcedPtr) return StatusType::FAILURE;

        shared_ptr<Squad> forcing = *forcingPtr;
        shared_ptr<Squad> forced  = *forcedPtr;

        if (forcing->isEmpty()) return StatusType::FAILURE;

        int forcingPower = forcing->getExperience() + forcing->getTotalAura() +
                           forcing->getTotalNenAbility().getEffectiveNenAbility();
        int forcedPower  = forced->getExperience() + forced->getTotalAura() +
                           forced->getTotalNenAbility().getEffectiveNenAbility();

        if (forcingPower <= forcedPower) return StatusType::FAILURE;

        AuraKey forcingAuraKey = { forcing->getTotalAura(), forcingSquadId };
        AuraKey forcedAuraKey  = { forced->getTotalAura(),  forcedSquadId };
        squads_by_aura.remove(forcingAuraKey);
        squads_by_aura.remove(forcedAuraKey);

        if (!forced->isEmpty()) {
            int lastForcingIndex = forcing->getLastHunterIndex();
            int firstForcedIndex = forced->getFirstHunterIndex();

            auto forcingOffsets = hunters.getOffsets(lastForcingIndex);
            NenAbility forcingTotalNen =
                forcingOffsets.nen + hunters.infoOfElement(lastForcingIndex)->nenAbility;

            int fightsOffset = forced->getFightCount() - forcing->getFightCount();

            hunters.unite(lastForcingIndex, firstForcedIndex, forcingTotalNen, fightsOffset);

            int newRoot = hunters.find(lastForcingIndex);
            hunters.infoOfRoot(newRoot).squad = forcing;
            forcing->setRootHunterIndex(newRoot);

            forcing->absorb(forced.get());
            
            int newLastIndex = forcing->getLastHunterIndex();
            auto newLastOffsets = hunters.getOffsets(newLastIndex);
            auto rootAdj = hunters.getRootAdjustment(newRoot);
            NenAbility newNen = newLastOffsets.nen - rootAdj.nen;
            int newFights = newLastOffsets.fights - rootAdj.fights;
            forcing->setLastHunterOffsets(newNen, newFights);
        } else {
            forcing->addExperience(forced->getExperience());
        }

        squads_by_id.remove(forcedSquadId);
        forced->markInactive();

        AuraKey newAuraKey = { forcing->getTotalAura(), forcingSquadId };
        squads_by_aura.insert(newAuraKey, forcing);

        return StatusType::SUCCESS;
    } catch (const std::bad_alloc&) {
        return StatusType::ALLOCATION_ERROR;
    }
}
