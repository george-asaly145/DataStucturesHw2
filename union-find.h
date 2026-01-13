#include <stdexcept>

template<typename ElemInfo, typename RootInfo>
class UnionFind {

    struct Cell {
        int parent;
        int set_size;

        ElemInfo elem_info;
        RootInfo root_info;

        Cell() : parent(-1), set_size(0), elem_info(), root_info() {}

        Cell(int p, int s, const ElemInfo &e, const RootInfo &r)
            : parent(p), set_size(s), elem_info(e), root_info(r) {}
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
        int r = x;
        while (arr[r].parent != r) {
            r = arr[r].parent;
        }

        int v = x;
        while (arr[v].parent != v) {
            int next = arr[v].parent;
            arr[v].parent = r;
            v = next;
        }

        return r;
    }

    bool sameSet(int a, int b) {
        return find(a) == find(b);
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

    int unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return ra;

        if (arr[ra].set_size < arr[rb].set_size) {
            int tmp = ra;
            ra = rb;
            rb = tmp;
        }

        arr[rb].parent = ra;
        arr[ra].set_size += arr[rb].set_size;


        return ra;
    }
};
