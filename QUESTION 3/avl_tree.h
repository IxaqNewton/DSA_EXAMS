#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <vector>

struct AVLNode {
    int key;
    int height;          // nodes on the longest path down
    AVLNode* left;
    AVLNode* right;
    explicit AVLNode(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
    AVLNode* root;

public:
    AVLTree();
    ~AVLTree();                                  // frees every node
    AVLTree(const AVLTree&) = delete;            // stops double-delete
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(int key);
    bool search(int key) const;
    std::vector<int> inorder() const;            // sorted listing
    std::vector<int> preorder() const;           // shows the tree shape
    std::vector<int> range(int lo, int hi) const;
    int  height() const;
    bool isValid() const;                        // checks BST rule and AVL rule
};

#endif
