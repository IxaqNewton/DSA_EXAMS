#include "avl_tree.h"
#include <algorithm>
#include <climits>
#include <cstdlib>
using namespace std;

namespace {

int h(AVLNode* n)       { return n ? n->height : 0; }
int balance(AVLNode* n) { return n ? h(n->left) - h(n->right) : 0; }
void update(AVLNode* n) { n->height = 1 + max(h(n->left), h(n->right)); }

// Fixes the Left-Left case
AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    y->left  = x->right;
    x->right = y;
    update(y);                           // y is now lower, so update it first
    update(x);
    return x;                            // x is the new top of this part
}

// Fixes the Right-Right case
AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    x->right = y->left;
    y->left  = x;
    update(x);
    update(y);
    return y;
}

// Update the height, then repair node if it is out of balance
AVLNode* fix(AVLNode* n) {
    update(n);
    int b = balance(n);
    if (b > 1) {                              // left side too tall
        if (balance(n->left) < 0)             // Left-Right case
            n->left = rotateLeft(n->left);    //   first rotation
        return rotateRight(n);                // Left-Left, or second rotation of LR
    }
    if (b < -1) {                             // right side too tall
        if (balance(n->right) > 0)            // Right-Left case
            n->right = rotateRight(n->right); //   first rotation
        return rotateLeft(n);                 // Right-Right, or second rotation of RL
    }
    return n;                                 // already balanced
}

AVLNode* insertAt(AVLNode* n, int key) {
    if (n == nullptr) return new AVLNode(key);
    if (key < n->key)      n->left  = insertAt(n->left, key);
    else if (key > n->key) n->right = insertAt(n->right, key);
    else return n;                            // member number already there
    return fix(n);                            // repair on the way back up
}

void inorderFrom(AVLNode* n, vector<int>& out) {
    if (!n) return;
    inorderFrom(n->left, out);
    out.push_back(n->key);
    inorderFrom(n->right, out);
}

void preorderFrom(AVLNode* n, vector<int>& out) {
    if (!n) return;
    out.push_back(n->key);
    preorderFrom(n->left, out);
    preorderFrom(n->right, out);
}

// Only visit parts of the tree that can hold numbers in [lo, hi]
void rangeFrom(AVLNode* n, int lo, int hi, vector<int>& out) {
    if (!n) return;
    if (lo < n->key) rangeFrom(n->left, lo, hi, out);
    if (lo <= n->key && n->key <= hi) out.push_back(n->key);
    if (hi > n->key) rangeFrom(n->right, lo, hi, out);
}

void destroy(AVLNode* n) {                    // delete children first, then the node
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

// Returns the height, or -1 if the BST rule or the AVL rule is broken
int check(AVLNode* n, long long lo, long long hi) {
    if (!n) return 0;
    if (n->key <= lo || n->key >= hi) return -1;   // BST rule broken
    int l = check(n->left,  lo, n->key);
    if (l < 0) return -1;
    int r = check(n->right, n->key, hi);
    if (r < 0) return -1;
    if (abs(l - r) > 1) return -1;                 // AVL rule broken
    if (n->height != 1 + max(l, r)) return -1;     // stored height is wrong
    return 1 + max(l, r);
}

} // end of helpers

AVLTree::AVLTree() : root(nullptr) {}
AVLTree::~AVLTree() { destroy(root); }

void AVLTree::insert(int key) { root = insertAt(root, key); }

bool AVLTree::search(int key) const {
    AVLNode* cur = root;
    while (cur) {
        if (key == cur->key) return true;
        cur = (key < cur->key) ? cur->left : cur->right;
    }
    return false;                                  // also false for an empty tree
}

vector<int> AVLTree::inorder() const  { vector<int> v; inorderFrom(root, v);  return v; }
vector<int> AVLTree::preorder() const { vector<int> v; preorderFrom(root, v); return v; }
vector<int> AVLTree::range(int lo, int hi) const {
    vector<int> v; rangeFrom(root, lo, hi, v); return v;
}
int  AVLTree::height() const  { return h(root); }
bool AVLTree::isValid() const { return check(root, LLONG_MIN, LLONG_MAX) >= 0; }
