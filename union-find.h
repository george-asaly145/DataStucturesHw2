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

        // Adjustment at root - only meaningful when this cell is a root
        // Used to handle union-by-size flips correctly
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

    // Path compression - does NOT include root's adjustment in the offsets
    int find(int x) {
        if (arr[x].parent == x) {
            return x;
        }

        // First pass: calculate total offset to root (NOT including root's adjustment)
        int curr = x;
        NenAbility totalNen;
        int totalFights = 0;

        while (arr[curr].parent != curr) {
            totalNen += arr[curr].nenToParent;
            totalFights += arr[curr].fightsToParent;
            curr = arr[curr].parent;
        }
        int root = curr;

        // Second pass: path compression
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

    // Returns offsets INCLUDING root's adjustment
    Offsets getOffsets(int x) {
        int r = find(x);

        NenAbility nen;
        int fights;

        if (x == r) {
            // x is the root - return just the adjustment
            nen = arr[r].nenAdjustment;
            fights = arr[r].fightsAdjustment;
        } else {
            // x is not root - add offset to root + root's adjustment
            nen = arr[x].nenToParent + arr[r].nenAdjustment;
            fights = arr[x].fightsToParent + arr[r].fightsAdjustment;
        }

        return {r, nen, fights};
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

    // Union-by-size with correct offset handling for flips
    // bNenOffset: the nen offset to add to b's tree (forcing squad's total nen)
    // bFightsOffset: the fights offset to add to b's tree
    int unite(int a, int b, const NenAbility& bNenOffset, int bFightsOffset) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return ra;

        // Get current adjustments at both roots
        NenAbility adjA = arr[ra].nenAdjustment;
        NenAbility adjB = arr[rb].nenAdjustment;
        int fAdjA = arr[ra].fightsAdjustment;
        int fAdjB = arr[rb].fightsAdjustment;

        if (arr[ra].set_size >= arr[rb].set_size) {
            // No flip: rb becomes child of ra
            arr[rb].parent = ra;

            // Calculate offset for rb so that b's hunters get correct values
            // Before: b hunter's offset = offset(h→rb) + adjB
            // After:  b hunter's offset = offset(h→rb) + offset(rb→ra) + adjA
            // We want: offset(h→rb) + adjB + bNenOffset = offset(h→rb) + offset(rb→ra) + adjA
            // So: offset(rb→ra) = adjB + bNenOffset - adjA
            arr[rb].nenToParent = adjB + bNenOffset - adjA;
            arr[rb].fightsToParent = fAdjB + bFightsOffset - fAdjA;

            arr[ra].set_size += arr[rb].set_size;
            // ra's adjustment stays the same
            return ra;
        } else {
            // Flip: ra becomes child of rb (because rb's tree is larger)
            arr[ra].parent = rb;

            // Update rb's adjustment so b's hunters get bNenOffset added
            // Before: b hunter's offset = offset(h→rb) + adjB
            // After:  b hunter's offset = offset(h→rb) + new_adjB
            // We want: new_adjB = adjB + bNenOffset
            arr[rb].nenAdjustment = adjB + bNenOffset;
            arr[rb].fightsAdjustment = fAdjB + bFightsOffset;

            // Calculate offset for ra so a's hunters keep original values
            // Before: a hunter's offset = offset(h→ra) + adjA
            // After:  a hunter's offset = offset(h→ra) + offset(ra→rb) + new_adjB
            // We want these equal: adjA = offset(ra→rb) + (adjB + bNenOffset)
            // So: offset(ra→rb) = adjA - adjB - bNenOffset
            arr[ra].nenToParent = adjA - adjB - bNenOffset;
            arr[ra].fightsToParent = fAdjA - fAdjB - bFightsOffset;

            arr[rb].set_size += arr[ra].set_size;
            return rb;
        }
    }
};

#endif // UNION_FIND_H
