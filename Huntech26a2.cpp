// You can edit anything you want in this file.
// However, you need to implement all public Huntech functions, which are provided below as a template.

#include "Huntech26a2.h"

Huntech::Huntech() {}

Huntech::~Huntech() {}

StatusType Huntech::add_squad(int squadId) {
    if(squadId <= 0){
        return StatusType::INVALID_INPUT;
    }

    if (squadIdMap.search(squadId)) {
        return StatusType::FAILURE;
    }

    shared_ptr<Squad> newSquad;
    try {
        newSquad = make_shared<Squad>(squadId);
    } catch (...) {
        return StatusType::ALLOCATION_ERROR;
    }

    if (!squadIdMap.insert(squadId, newSquad)) {
        return StatusType::ALLOCATION_ERROR;
    }
    
    AuraKey key = {0, squadId};
    try {
        squads.insert(key, newSquad);
    } catch (...) {
        squadIdMap.remove(squadId);
        return StatusType::ALLOCATION_ERROR;
    }
    
    return StatusType::SUCCESS;
}

StatusType Huntech::remove_squad(int squadId) {
    return StatusType::FAILURE;
}

StatusType Huntech::add_hunter(int hunterId,
                               int squadId,
                               const NenAbility &nenType,
                               int aura,
                               int fightsHad)
{
    return StatusType::FAILURE;
}

output_t<int> Huntech::squad_duel(int squadId1, int squadId2) {
    return 0;
}

output_t<int> Huntech::get_hunter_fights_number(int hunterId) {
    return 0;
}

output_t<int> Huntech::get_squad_experience(int squadId) {
    return 0;
}

output_t<int> Huntech::get_ith_collective_aura_squad(int i) {
    return 0;
}

output_t<NenAbility> Huntech::get_partial_nen_ability(int hunterId) {
    return NenAbility();
}

StatusType Huntech::force_join(int forcingSquadId, int forcedSquadId) {
    return StatusType::FAILURE;
}
