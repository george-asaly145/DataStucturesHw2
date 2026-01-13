#include <iostream>
using namespace std;

class HashTable {
    enum State { EMPTY, OCCUPIED, DELETED };

    int* keys;
    State* state;

    int capacity;
    int count;
    int used;

public:
    HashTable() {
        
    }
};