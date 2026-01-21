#include <iostream>
using namespace std;

template<typename T>
class HashTable {
    enum State { EMPTY, OCCUPIED, DELETED };

    int* keys;
    T* values;
    State* state;

    int capacity;
    int count;
    int used;

public:
    HashTable() : keys(nullptr), values(nullptr), state(nullptr),
                  capacity(7), count(0), used(0)
    {
        keys = new int[capacity];
        values = new T[capacity];
        state = new State[capacity];
        for (int i = 0; i < capacity; i++) state[i] = EMPTY;
    }

    ~HashTable() {
        delete[] keys;
        delete[] values;
        delete[] state;
    }

    // Simple hash function with linear probing
    int hash(int key) const { 
        return ((key % capacity) + capacity) % capacity; 
    }
    
    // Linear probe: just add 1 each time (always covers all slots)
    int probe(int idx, int i) const {
        return (idx + i) % capacity;
    }

    bool placeNoRehash(int key, const T& value) {
        int firstDeleted = -1;
        int h = hash(key);

        for (int i = 0; i < capacity; i++) {
            int idx = probe(h, i);

            if (state[idx] == OCCUPIED) {
                if (keys[idx] == key) return false; // already exists
                continue;
            }

            if (state[idx] == DELETED) {
                if (firstDeleted == -1) firstDeleted = idx;
                continue;
            }

            // Found EMPTY slot
            int target = (firstDeleted != -1) ? firstDeleted : idx;

            if (state[target] == EMPTY) used++;
            state[target] = OCCUPIED;
            keys[target] = key;
            values[target] = value;
            count++;
            return true;
        }

        if (firstDeleted != -1) {
            state[firstDeleted] = OCCUPIED;
            keys[firstDeleted] = key;
            values[firstDeleted] = value;
            count++;
            return true;
        }

        return false;
    }

    void rebuild(int newCap) {
        int oldCap = capacity;
        int* oldKeys = keys;
        T* oldValues = values;
        State* oldState = state;

        capacity = newCap;
        keys = new int[capacity];
        values = new T[capacity];
        state = new State[capacity];
        for (int i = 0; i < capacity; i++) state[i] = EMPTY;

        count = 0;
        used = 0;

        for (int i = 0; i < oldCap; i++) {
            if (oldState[i] == OCCUPIED) {
                placeNoRehash(oldKeys[i], oldValues[i]);
            }
        }

        delete[] oldKeys;
        delete[] oldValues;
        delete[] oldState;
    }

    void rehashGrow() { rebuild(capacity * 2 + 1); }  // Keep odd for slightly better distribution

    void rehashShrink() {
        int newCap = capacity / 2;
        if (newCap < 7) newCap = 7;
        rebuild(newCap);
    }

    bool search(int key, T* outValue = nullptr) const {
        int h = hash(key);
        for (int i = 0; i < capacity; i++) {
            int idx = probe(h, i);

            if (state[idx] == EMPTY) return false;

            if (state[idx] == OCCUPIED && keys[idx] == key) {
                if (outValue) *outValue = values[idx];
                return true;
            }
        }
        return false;
    }

    bool insert(int key, const T& value) {
        if (count * 2 >= capacity) rehashGrow();
        return placeNoRehash(key, value);
    }

    bool remove(int key) {
        int h = hash(key);
        for (int i = 0; i < capacity; i++) {
            int idx = probe(h, i);

            if (state[idx] == EMPTY) return false;

            if (state[idx] == OCCUPIED && keys[idx] == key) {
                state[idx] = DELETED;
                count--;

                if (count * 4 <= capacity && capacity > 7) rehashShrink();

                return true;
            }
        }
        return false;
    }

    T* findPtr(int key) {
        int h = hash(key);
        for (int i = 0; i < capacity; i++) {
            int idx = probe(h, i);
            if (state[idx] == EMPTY) return nullptr;
            if (state[idx] == OCCUPIED && keys[idx] == key) return &values[idx];
        }
        return nullptr;
    }

    const T* findPtr(int key) const {
        int h = hash(key);
        for (int i = 0; i < capacity; i++) {
            int idx = probe(h, i);
            if (state[idx] == EMPTY) return nullptr;
            if (state[idx] == OCCUPIED && keys[idx] == key) return &values[idx];
        }
        return nullptr;
    }

    template <typename Func>
    void forEachOccupied(Func f) const {
        for (int i = 0; i < capacity; i++) {
            if (state[i] == OCCUPIED) {
                f(keys[i], values[i]);
            }
        }
    }
};
