// 
// 234218 Data Structures 1.
// Semester: 2026A (Winter).
// Wet Exercise #2 - Huntech.
// 
// The following header file contains all methods we expect you to implement.
// You MAY add private methods and fields of your own.
// DO NOT erase or modify the signatures of the public methods.
// DO NOT modify the preprocessors in this file.
// DO NOT use the preprocessors in your other code files.
// 

#ifndef HUNTECH26A2_H_
#define HUNTECH26A2_H_
#include <memory>
using namespace std;

#include "wet2util.h"
#include "union-find.h"
#include "hunter.h"
#include "AVL.h"
#include "squad.h"
#include "hash.h"

class Huntech {
private:
    struct AuraKey {
        long long aura;
        int squadId;
        bool operator<(const AuraKey& o) const {
            if (aura != o.aura) return aura < o.aura;
            return squadId < o.squadId;
        }
        bool operator>(const AuraKey& o) const { return o < *this; }
    };
    struct SquadRootInfo {
        shared_ptr<Squad> squad;
        // Note: counter removed - now stored in Squad as fightCount
        SquadRootInfo() : squad(nullptr) {}
        SquadRootInfo(shared_ptr<Squad> s) : squad(s) {}
    };
    UnionFind<HunterElemInfo,SquadRootInfo> hunters;
    AVL<AuraKey,shared_ptr<Squad>> squads_by_aura;
    AVL<int,shared_ptr<Squad>> squads_by_id;
    HashTable<int> hunterIdMap;
    HashTable<shared_ptr<Squad>> squadIdMap;

public:
    // <DO-NOT-MODIFY> {

    Huntech();
    virtual ~Huntech();

    StatusType add_squad(int squadId);
    
    StatusType remove_squad(int squadId);
    
    StatusType add_hunter(int hunterId,
                          int squadId,
                          const NenAbility &nenType,
                          int aura,
                          int fightsHad);

    output_t<int> squad_duel(int squadId1, int squadId2);

    output_t<int> get_hunter_fights_number(int hunterId);

    output_t<int> get_squad_experience(int squadId);

    output_t<int> get_ith_collective_aura_squad(int i);

    output_t<NenAbility> get_partial_nen_ability(int hunterId);

    StatusType force_join(int forcingSquadId, int forcedSquadId);

    // } </DO-NOT-MODIFY>
};

#endif // HUNTECH26A2_H_
