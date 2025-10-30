#include <iostream>
#include <cmath>
#include <chrono>
#include <thread>
#include <omp.h>

using namespace std;

class Node {
public:
    int key, data = 0, size = 1, height = 1, bf = 0;
    Node* left = nullptr;
    Node* right = nullptr;
    Node* parent = nullptr;

    Node(int key) {
        this->key = key;
    }

    int getHeight() {
        if (this == nullptr) return 0;
        return this->height;
    }

    int getSize() {
        if (this == nullptr) return 0;
        return this->size;
    }
};

class AVL {
public:
    Node* root = nullptr;

    int getHeight() {
        if (root == nullptr) return 0;
        return root->height;
    }

    int getSize() {
        if (root == nullptr) return 0;
        return root->size;
    }

    int rank(Node* x, int key) {
        // Return the rank of the node with the given key in the subtree rooted at x
        if (x == nullptr) return 0;
        if (key < x->key) return rank(x->left, key);
        else if (key > x->key) return 1 + (x->left == nullptr ? 0 : x->left->size) + rank(x->right, key);
        else return 1 + (x->left == nullptr ? 0 : x->left->size);
    }

    Node* searchrec(int key, Node* x) {
        if (x == nullptr) return nullptr;
        if (key == x->key) return x;
        else if (key < x->key) return searchrec(key, x->left);
        else return searchrec(key, x->right);
    }

    Node* search(int key) {
        return searchrec(key, root);
    }

    void insert(Node* x) {
        if (root == nullptr) root = x;
        else insertnode(x, root);
    }

    void insertnode(Node* x, Node* y) {
        if (x->key == y->key) return; // ignore duplicate key
        if (x->key < y->key) {
            if (y->left == nullptr) {
                y->left = x;
                x->parent = y;
            } else {
                insertnode(x, y->left);
            }
        }
        if (x->key > y->key) {
            if (y->right == nullptr) {
                y->right = x;
                x->parent = y;
            } else {
                insertnode(x, y->right);
            }
        }
        recalc(y); // recalculate y's height, size, and bf
        fixme(y);  // fix y if its balance factor is violated
    }

    void fixme(Node* x);

    void Transplant(Node* x, Node* y);

    void rrotate(Node* x);

    void lrotate(Node* x);

    Node* select(Node* x, int i);

    Node* tallchild(Node* x);

    void recalc(Node* x);

    void inorder(Node* p);

    void fixup(Node* x);

    void deleteNode(Node* x);

    void deleteKey(int key);
};

void AVL::fixme(Node* x) {
    //fix x if its balance factor is violated

    recalc(x); // recalculate what's new height and bf of x are
    // Uncomment one of the below two statements
    if ((x->bf <= 1) && (x->bf >= -1)) return; // AVL tree
    // if (true) return; // just BST
    Node* y = tallchild(x);
    Node* z = tallchild(y);
    // 4 cases of rotations // Fill them up
    if ((y == x->left) && (z == y->left)) { rrotate(x); }
    else if ((y == x->left) && (z == y->right)) { lrotate(y); rrotate(x); }
    else if ((y == x->right) && (z == y->left)) { rrotate(y); lrotate(x); }
    else if ((y == x->right) && (z == y->right)) { lrotate(x); }
}

void AVL::Transplant(Node* x, Node* y) {
    // Put node y in place of x in the tree
    // x along with its subtree will be orphaned from the tree
    // Assumes x is not nullptr
    if (x->parent == nullptr) root = y;
    else if (x->parent->left == x) x->parent->left = y;
    else x->parent->right = y;
    if (y != nullptr) y->parent = x->parent;
}

void AVL::rrotate(Node* x) {
    // Assumes x->left is not nullptr
    Node* y = x->left;
    Transplant(y, y->right);
    Transplant(x, y);
    y->right = x;
    x->parent = y;
    recalc(x);
    recalc(y);
}

void AVL::lrotate(Node* x) {
    // Assumes x->right is not nullptr
    Node* y = x->right;
    x->right = y->left;
    if (y->left != nullptr) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == nullptr) root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
    recalc(x);
    recalc(y);
}

Node* AVL::select(Node* x, int i) {
    if (x == nullptr) return nullptr;
    int r = x->left == nullptr ? 0 : x->left->size;
    if (i == r + 1) return x;
    else if (i < r + 1) return select(x->left, i);
    else return select(x->right, static_cast<int>(i - r - 1));
}

Node* AVL::tallchild(Node* x) {
    if (x == nullptr) return nullptr;
    else if (x->left == nullptr) return x->right;
    else if (x->right == nullptr) return x->left;
    else if (x->left->height > x->right->height) return x->left;
    else return x->right;
}
    
    void AVL::recalc(Node* x) {
    // Recalculate x's height, size, and bf 
    // Assumes its children are correctly recalculated
    if (x == nullptr) return;
    if ((x->left != nullptr) && (x->right != nullptr)) {
        x->height = 1 + max(x->left->height, x->right->height);
        x->size = 1 + x->left->size + x->right->size;
        x->bf = x->left->height - x->right->height;
    }
    else if (x->right != nullptr) {
        x->height = 1 + x->right->height;
        x->size = 1 + x->right->size;
        x->bf = -x->right->height;
    }
    else if (x->left != nullptr) {
        x->height = 1 + x->left->height;
        x->size = 1 + x->left->size;
        x->bf = x->left->height;
    }
    else {
        x->height = 1;
        x->size = 1;
        x->bf = 0;
    }
}

void AVL::inorder(Node* p) {
    // Helpful for debugging
    if (p == nullptr) return;
    inorder(p->left);
    cout << p->key << " ";
    inorder(p->right);
}

void AVL::deleteNode(Node* x) {
    /* Case 1:  x is a leaf */
    if (x->left == nullptr && x->right == nullptr) {
        x->parent->left == x ? x->parent->left = nullptr : x->parent->right = nullptr;
        delete x;
        return;
    }
    /* Case 2:  x has one child */
    if (x->left == nullptr) {
        x->parent->left == x ? x->parent->left = x->right : x->parent->right = x->right;
        x->right->parent = x->parent;
        delete x;
        return;
    }
    if (x->right == nullptr) {
        x->parent->left == x ? x->parent->left = x->left : x->parent->right = x->left;
        x->left->parent = x->parent;
        delete x;
        return;
    }
    /* Case 3: x has two children */
    Node* y = x->right;
    while (y->left != nullptr) y = y->left; // get successor
    if (y->parent == x) { // Subcase 3.1
        y->left = x->left;
        x->left->parent = y;
        x->parent->left == x ? x->parent->left = y : x->parent->right = y;
        y->parent = x->parent;
        recalc(x->parent);
        fixme(y);
        delete x;
    }
    else { // Subcase 3.2
        Transplant(y, y->right);
        y->right = x->right; y->left = x->left;
        x->right->parent = x->left->parent = y;
        x->parent->left == x ? x->parent->left = y : x->parent->right = y;
        y->parent = x->parent;
        recalc(y);
        fixme(y->right);
        delete x;
    }
}

void AVL::deleteKey(int key) {
    Node* x = search(key);
    if (x != nullptr) deleteNode(x);
}

int main() {

    AVL b;

    int n = 100000;
    auto startTime = chrono::high_resolution_clock::now();
    for (int i = 1; i <= n; i++) {
        // Uncomment one of the below two statements
        //Node* p = new Node((i * 7637 + 571) % n + 1); // random inserts
         Node* p = new Node(i); // sequential inserts
        b.insert(p);
    }

    auto endTime = chrono::high_resolution_clock::now();

    //cout << "n = " << b.getSize() << " h = " << b.getHeight();
    //cout << " h/log n = " << b.getHeight() / (log(b.getSize()) / log(2)) << endl;
    //cout << "Total Time = " << chrono::duration_cast<chrono::microseconds>(endTime - startTime).count() / 1000.0 << " micsec";
    //cout << " Avg time per ins " << chrono::duration_cast<chrono::microseconds>(endTime - startTime).count() / 1000.0 / b.getSize() << " micsec" << endl;

    cout << b.select(b.root, n / 2)->key << endl;

    return 0;
}
