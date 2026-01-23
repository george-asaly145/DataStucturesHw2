#ifndef UNION_FIND_H
#define UNION_FIND_H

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
        NenAbility nenAdjustment;
        int fightsAdjustment;

        Cell() : parent(-1), set_size(0), elem_info(), root_info(),
                 nenToParent(), fightsToParent(0),
                 nenAdjustment(), fightsAdjustment(0) {}

        Cell(int p, int s, const ElemInfo &e, const RootInfo &r)
            : parent(p), set_size(s), elem_info(e), root_info(r),
              nenToParent(), fightsToParent(0),
              nenAdjustment(), fightsAdjustment(0) {}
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

        int newCap;
        if (capacity == 0) {
            newCap = 1;
        } else {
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
        NenAbility nen;
        int fights;

        if (x == r) {
            nen = arr[r].nenAdjustment;
            fights = arr[r].fightsAdjustment;
        } else {
            nen = arr[x].nenToParent + arr[r].nenAdjustment;
            fights = arr[x].fightsToParent + arr[r].fightsAdjustment;
        }
        return {r, nen, fights};
    }

    Offsets getRootAdjustment(int root) {
        return {root, arr[root].nenAdjustment, arr[root].fightsAdjustment};
    }

    Offsets getOffsets_add_hunter(int knownRoot, const NenAbility& prevNen, int prevFights) {
        NenAbility nen = prevNen + arr[knownRoot].nenAdjustment;
        int fights = prevFights + arr[knownRoot].fightsAdjustment;
        return {knownRoot, nen, fights};
    }

    void setParentChain(int b, int parentNode, int rootOfSet,
                        const NenAbility& desiredNenPrefix, int desiredFightsPrefix,
                        const NenAbility& parentNenPrefix, int parentFightsPrefix) {
        arr[b].parent = parentNode;
        arr[b].nenToParent = desiredNenPrefix - parentNenPrefix;
        arr[b].fightsToParent = desiredFightsPrefix - parentFightsPrefix;
        arr[rootOfSet].set_size += arr[b].set_size;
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

        NenAbility adjA = arr[ra].nenAdjustment;
        NenAbility adjB = arr[rb].nenAdjustment;
        int fAdjA = arr[ra].fightsAdjustment;
        int fAdjB = arr[rb].fightsAdjustment;

        if (arr[ra].set_size >= arr[rb].set_size) {
            arr[rb].parent = ra;

            arr[rb].nenToParent = adjB + bNenOffset - adjA;
            arr[rb].fightsToParent = fAdjB + bFightsOffset - fAdjA;

            arr[ra].set_size += arr[rb].set_size;
            return ra;
        } else {
            arr[ra].parent = rb;

            arr[rb].nenAdjustment = adjB + bNenOffset;
            arr[rb].fightsAdjustment = fAdjB + bFightsOffset;

            arr[ra].nenToParent = adjA - adjB - bNenOffset;
            arr[ra].fightsToParent = fAdjA - fAdjB - bFightsOffset;

            arr[rb].set_size += arr[ra].set_size;
            return rb;
        }
    }
};

#endif
