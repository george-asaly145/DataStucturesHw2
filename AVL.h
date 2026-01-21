#ifndef AVL_H
#define AVL_H
#include <stdexcept>

template<typename K, typename T>
class AVL {
    struct Node {
        K key;
        T data;
        Node *left;
        Node *right;
        int left_height;
        int right_height;
        int subtreeSize;

        Node(const K &k, const T &d): key(k), data(d), left(nullptr),
                                      right(nullptr)
                                      , left_height(0), right_height(0),subtreeSize(1) {
        }
    };

    Node *root;

public:
    AVL() : root(nullptr) {
    }

    int height(Node *n) {
        if (!n) return 0;
        int max = n->left_height > n->right_height
                      ? n->left_height
                      : n->right_height;
        return 1 + max;
    }

    int balanceFactor(Node *n) {
        return n->left_height - n->right_height;
    }

    void update(Node *n) {
        if (!n) return;
        n->left_height = height(n->left);
        n->right_height = height(n->right);
        n->subtreeSize = 1 + size(n->left) + size(n->right);

    }

    Node *insert(T data, K key, Node *currNode) {
        if (currNode == nullptr) {
            return new Node(key, data);
        }
        if (key > currNode->key) {
            currNode->right = insert(data, key, currNode->right);
        } else if (key < currNode->key) {
            currNode->left = insert(data, key, currNode->left);
        }
        update(currNode);
        if (balanceFactor(currNode) == 2 && balanceFactor(currNode->left) >=
            0) {
            return LL(currNode);
        }
        if (balanceFactor(currNode) == 2 && balanceFactor(currNode->left) == -
            1) {
            return LR(currNode);
        }
        if (balanceFactor(currNode) == -2 && balanceFactor(currNode->right) <=
            0) {
            return RR(currNode);
        }
        if (balanceFactor(currNode) == -2 && balanceFactor(currNode->right) ==
            1) {
            return RL(currNode);
        }
        return currNode;
    }

    void insert(K key, T data) {
        root = insert(data, key, root);
    }

    Node *remove(K key, Node *currNode) {
        if (currNode == nullptr)
            return nullptr;


        if (key > currNode->key) {
            currNode->right = remove(key, currNode->right);
        } else if (key < currNode->key) {
            currNode->left = remove(key, currNode->left);
        } else {
            if (!currNode->left && !currNode->right) {
                delete currNode;
                return nullptr;
            }
            if (!currNode->left) {
                Node *temp = currNode->right;
                delete currNode;
                return temp;
            }
            if (!currNode->right) {
                Node *temp = currNode->left;
                delete currNode;
                return temp;
            }
            Node *successor = currNode->right;
            while (successor->left)
                successor = successor->left;

            currNode->key = successor->key;
            currNode->data = successor->data;
            currNode->right = remove(successor->key, currNode->right);
        }
        update(currNode);
        if (balanceFactor(currNode) == 2 && balanceFactor(currNode->left) >=
            0) {
            return LL(currNode);
        }
        if (balanceFactor(currNode) == 2 && balanceFactor(currNode->left) == -
            1) {
            return LR(currNode);
        }
        if (balanceFactor(currNode) == -2 && balanceFactor(currNode->right) <=
            0) {
            return RR(currNode);
        }
        if (balanceFactor(currNode) == -2 && balanceFactor(currNode->right) ==
            1) {
            return RL(currNode);
        }


        return currNode;
    }

    void remove(K key) {
        root = remove(key, root);
    }

    Node *LL(Node *head) {
        Node *newRoot = head->left;
        head->left = head->left->right;
        newRoot->right = head;

        update(head);
        update(newRoot);

        return newRoot;
    }

    Node *RR(Node *head) {
        Node *newRoot = head->right;
        head->right = head->right->left;
        newRoot->left = head;

        update(head);
        update(newRoot);

        return newRoot;
    }

    Node *LR(Node *head) {
        Node *A = head;
        Node *B = head->left;
        Node *C = B->right;

        B->right = C->left;
        A->left = C->right;

        C->left = B;
        C->right = A;

        update(B);
        update(A);
        update(C);

        return C;
    }


    Node *RL(Node *head) {
        Node *A = head;
        Node *B = head->right;
        Node *C = B->left;

        B->left = C->right;
        A->right = C->left;

        C->right = B;
        C->left = A;

        update(B);
        update(A);
        update(C);

        return C;
    }

    T *find(const K &key) {
        return findHelper(root, key);
    }


    T *findHelper(Node *node, const K &key) {
        if (!node) return nullptr;

        if (key < node->key)
            return findHelper(node->left, key);

        if (node->key < key)
            return findHelper(node->right, key);

        return &(node->data);
    }

    ~AVL() { clear(root); }

    void clear(Node *rootNode) {
        if (!rootNode) return;
        clear(rootNode->left);
        clear(rootNode->right);
        delete rootNode;
    }

    bool isEmpty() const {
        return root == nullptr;
    }

    K getRootKey() const {
        return root->key;
    }

    void deleteData() {
        deleteDataHelper(root);
        root = nullptr;
    }

    void deleteDataHelper(Node *curr) {
        if (!curr) {
            return;
        }
        deleteDataHelper(curr->left);
        deleteDataHelper(curr->right);
        delete curr->data;
        delete curr;
    }
    int size(Node* n) const {
        return n ? n->subtreeSize : 0;
    }
    T* select(int k) {
        if (!root || k < 0 || k >= size(root)) return nullptr;
        Node* cur = root;
        while (cur) {
            int leftSize = size(cur->left);
            if (k < leftSize) {
                cur = cur->left;
            } else if (k == leftSize) {
                return &(cur->data);
            } else {
                k -= leftSize + 1;
                cur = cur->right;
            }
        }
        return nullptr;
    }

    T* selectReverse(int i) {
        if (i < 0 || i >= size(root)) return nullptr;
        Node* n = selectNode(root, size(root) - 1 - i);
        return n ? &n->data : nullptr;
    }

    Node* selectNode(Node* node, int i) {
        if (!node) return nullptr;

        int leftSize = size(node->left);
        if (i < leftSize) return selectNode(node->left, i);
        if (i == leftSize) return node;
        return selectNode(node->right, i - leftSize - 1);
    }
    int getSize() const {
        return size(root);
    }

};

#endif
