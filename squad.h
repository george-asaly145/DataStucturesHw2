

using namespace std;

#include "hash.h"

class Squad {
    int squad_id;

    HashTable<shared_ptr<Hunter>> hunters_in_squad;

    int expertise;
    int num_hunters;

public:
     Squad(int id): squad_id(id), hunters_in_squad(), expertise(0),
    num_hunters(0){}

    int getId() const { return squad_id; }
    int getExpertise() const { return expertise; }
    int getSize() const { return num_hunters; }

    bool addHunter(const shared_ptr<Hunter>& h) {
        if (!h) return false;
        bool ok = hunters_in_squad.insert(h->getId(), h);
        if (!ok) return false;

        num_hunters++;
        return true;
    }

    bool hasHunter(int hunterId) const {
        return hunters_in_squad.search(hunterId);
    }

    bool removeHunter(int hunterId) {
        bool ok = hunters_in_squad.remove(hunterId);
        if (!ok) return false;


        num_hunters--;
        return true;
    }
};

