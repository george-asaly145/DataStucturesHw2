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

    int h1(int key) const { return key % capacity; }
    int h2(int key) const { return 1 + (key % (capacity - 1)); }
    int hash(int key, int i) const { return (h1(key) + i * h2(key)) % capacity; }

    bool placeNoRehash(int key, const T& value) {
        int firstDeleted = -1;

        for (int i = 0; i < capacity; i++) {
            int idx = hash(key, i);

            if (state[idx] == OCCUPIED) {
                if (keys[idx] == key) return false; // already exists
                continue;
            }

            if (state[idx] == DELETED) {
                if (firstDeleted == -1) firstDeleted = idx;
                continue;
            }

            int target = (firstDeleted != -1) ? firstDeleted : idx;

            if (state[target] == EMPTY) used++; // became non-empty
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

    void rehashGrow() { rebuild(capacity * 2); }

    void rehashShrink() {
        if (capacity > 7) rebuild(capacity / 2);
    }

    bool search(int key, T* outValue = nullptr) const {
        for (int i = 0; i < capacity; i++) {
            int idx = hash(key, i);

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
        for (int i = 0; i < capacity; i++) {
            int idx = hash(key, i);

            if (state[idx] == EMPTY) return false;

            if (state[idx] == OCCUPIED && keys[idx] == key) {
                state[idx] = DELETED;
                count--;

                if (count * 4 <= capacity) rehashShrink();

                return true;
            }
        }
        return false;
    }

    T* findPtr(int key) {
        for (int i = 0; i < capacity; i++) {
            int idx = hash(key, i);
            if (state[idx] == EMPTY) return nullptr;
            if (state[idx] == OCCUPIED && keys[idx] == key) return &values[idx];
        }
        return nullptr;
    }

    const T* findPtr(int key) const {
        for (int i = 0; i < capacity; i++) {
            int idx = hash(key, i);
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
