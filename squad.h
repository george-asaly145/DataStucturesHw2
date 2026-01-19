#ifndef SQUAD_H_ 
#define SQUAD_H_
#include <memory> 
using namespace std;

#include "hunter.h"
class Squad {
    int squad_id;
    int expertise;
    int num_hunters;
    int totalAura;
    NenAbility totalNenAbility;
    int fightsAdded;

public:
    Squad(int id): squad_id(id), expertise(0),
    num_hunters(0), totalAura(0), totalNenAbility(), fightsAdded(0){}

    int getId() const { return squad_id; }
    int getExpertise() const { return expertise; }
    int getSize() const { return num_hunters; }
    int getTotalAura() const { return totalAura; }
    NenAbility getTotalNenAbility() const { return totalNenAbility; }
    int getFightsAdded() const { return fightsAdded; }
    void addExpertise(int exp) { expertise+=exp; }
    void addFightsAdded(int delta) { fightsAdded += delta; }

    bool addHunter(const shared_ptr<Hunter>& h) {
        if (!h) return false;
        num_hunters++;
        totalAura += h->getAura();
        totalNenAbility += h->getAbility();
        h->setSquadId(squad_id);
        return true;
    }
};

#endif