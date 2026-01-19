#ifndef SQUAD_H_ 
#define SQUAD_H_
#include <memory> 
using namespace std;

#include "hash.h"
#include "Hunter.h"
class Squad {
    int squad_id;

    HashTable<shared_ptr<Hunter>> hunters_in_squad;

    int expertise;
    int num_hunters;

    int totalAura;
    NenAbility totalNenAbility;

public:
     Squad(int id): squad_id(id), hunters_in_squad(), expertise(0),
    num_hunters(0), totalAura(0), totalNenAbility(){}

    int getId() const { return squad_id; }
    int getExpertise() const { return expertise; }
    int getSize() const { return num_hunters; }
    int getTotalAura() const { return totalAura; }
    NenAbility getTotalNenAbility() const { return totalNenAbility; }
    void addExpertise(int exp) { expertise+=exp; }

    bool addHunter(const shared_ptr<Hunter>& h) {
        if (!h) return false;
        bool ok = hunters_in_squad.insert(h->getId(), h);
        if (!ok) return false;

        num_hunters++;
        totalAura += h->getAura();
        totalNenAbility += h->getAbility();
        h->setSquadId(squad_id);
        return true;
    }

    bool hasHunter(int hunterId) const {
        return hunters_in_squad.search(hunterId);
    }

    bool removeHunter(int hunterId) {
        shared_ptr<Hunter>* p = hunters_in_squad.findPtr(hunterId);
        if (!p) return false;
        shared_ptr<Hunter> h = *p; 
        num_hunters--;
        totalAura -= h->getAura();
        totalNenAbility -= h->getAbility();
        bool ok = hunters_in_squad.remove(hunterId);
        if (!ok) return false;
        return true;
    }
};

#endif