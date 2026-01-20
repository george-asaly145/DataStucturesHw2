#include <stdexcept>
#include "wet2util.h"

template<typename ElemInfo, typename RootInfo>
class UnionFind {

    struct Cell {
        int parent;
        int set_size;

        ElemInfo elem_info;
        RootInfo root_info;

        NenAbility nenToParent;
        int fightsToParent;

        Cell() : parent(-1), set_size(0), elem_info(), root_info(), nenToParent(), fightsToParent(0) {}

        Cell(int p, int s, const ElemInfo &e, const RootInfo &r)
            : parent(p), set_size(s), elem_info(e), root_info(r), nenToParent(), fightsToParent(0) {}
    };

    Cell *arr;
    int capacity;
    int n;

public:
    UnionFind() : arr(nullptr), capacity(0), n(0) {}

    UnionFind(const UnionFind &other) = delete;
    UnionFind &operator=(const UnionFind &other) = delete;

    ~UnionFind() {
        delete[] arr;
    }

    int size() const {
        return n;
    }

    bool isEmpty() const {
        return n == 0;
    }

    void clear() {
        delete[] arr;
        arr = nullptr;
        capacity = 0;
        n = 0;
    }

    void ensureCapacity(int needed) {
        if (needed <= capacity) return;

        int newCap ;
        if(capacity == 0){
            newCap = 1;
        }
        else{
            newCap = capacity;
        }
        while (newCap < needed) {
        newCap *= 2;
        }
        Cell *newArr = new Cell[newCap];

        for (int i = 0; i < n; i++) {
            newArr[i] = arr[i];
        }

        delete[] arr;
        arr = newArr;
        capacity = newCap;
    }


    int makeSet(const ElemInfo &elemInfo, const RootInfo &rootInfo) {
        ensureCapacity(n + 1);
        arr[n] = Cell(n, 1, elemInfo, rootInfo);
        return n++;
    }

    int find(int x) {
        if (arr[x].parent == x) {
            return x;
        }

        int curr = x;
        NenAbility totalNen;
        int totalFights = 0;

        while (arr[curr].parent != curr) {
            totalNen += arr[curr].nenToParent;
            totalFights += arr[curr].fightsToParent;
            curr = arr[curr].parent;
        }
        int root = curr;

        curr = x;
        NenAbility accumulated;
        int accumulatedFights = 0;

        while (arr[curr].parent != curr) {
            int nextParent = arr[curr].parent;

            NenAbility oldNen = arr[curr].nenToParent;
            int oldFights = arr[curr].fightsToParent;

            arr[curr].parent = root;
            arr[curr].nenToParent = totalNen - accumulated;
            arr[curr].fightsToParent = totalFights - accumulatedFights;

            accumulated += oldNen;
            accumulatedFights += oldFights;

            curr = nextParent;
        }

        return root;
    }

    bool sameSet(int a, int b) {
        return find(a) == find(b);
    }

    struct Offsets {
        int root;
        NenAbility nen;
        int fights;
    };

    Offsets getOffsets(int x) {
        int r = find(x);
        if (x == r) {
            return {r, NenAbility(), 0};
        }
        return {r, arr[x].nenToParent, arr[x].fightsToParent};
    }

    int setSize(int x) {
        int r = find(x);
        return arr[r].set_size;
    }

    ElemInfo &infoOfElement(int x) {
        return arr[x].elem_info;
    }

    RootInfo &infoOfRoot(int x) {
        int r = find(x);
        return arr[r].root_info;
    }

    int unite(int a, int b, const NenAbility& bNenOffset, int bFightsOffset) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return ra;
        arr[rb].parent = ra;
        arr[rb].nenToParent = bNenOffset;
        arr[rb].fightsToParent = bFightsOffset;
        arr[ra].set_size += arr[rb].set_size;

        return ra;
    }

};
