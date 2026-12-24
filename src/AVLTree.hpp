#ifndef AVLTREE_HPP
#define AVLTREE_HPP

#include <iostream>
#include <algorithm>

struct AVLNode {
    int key;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode (int k) : key( k ), left(nullptr), right( nullptr ), height (1) {}
};

class AVLTree {
private:
    AVLNode* root;

    int getHeight( AVLNode* node ) const {
        return node == nullptr ? 0 : node->height;
    }

    int getBalanceFactor (AVLNode* node) const {
        return node == nullptr ? 0 : getHeight(node->left) - getHeight (node->right);
    }

    void updateHeight(AVLNode* node) {
        if ( node != nullptr ) {
            node->height = 1 + std::max( getHeight(node->left), getHeight (node->right) );
        }
    }

    AVLNode* rotateRight(AVLNode* y ) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight (x);
        return x;
    }

    AVLNode* rotateLeft (AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight( x );
        updateHeight(y);
        return y;
    }

    AVLNode* rebalance( AVLNode* node) {
        updateHeight(node);
        int balance = getBalanceFactor (node);

        if(balance > 1 && getBalanceFactor( node->left ) >= 0) {
            return rotateRight(node);
        }
        if (balance > 1 && getBalanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left );
            return rotateRight(node);
        }
        if ( balance < -1 && getBalanceFactor(node->right) <= 0 ) {
            return rotateLeft (node);
        }
        if (balance < -1 && getBalanceFactor(node->right) > 0) {
            node->right = rotateRight( node->right);
            return rotateLeft(node);
        }
        return node;
    }

    AVLNode* insertNode (AVLNode* node, int key, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new AVLNode( key );
        }

        if ( key < node->key) {
            node->left = insertNode(node->left, key, inserted);
        } else if (key > node->key ) {
            node->right = insertNode (node->right, key, inserted);
        } else {
            inserted = false;
            return node;
        }

        return rebalance(node);
    }

    AVLNode* minValueNode(AVLNode* node ) const {
        AVLNode* current = node;
        while(current != nullptr && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    AVLNode* deleteNode(AVLNode* node, int key, bool& deleted) {
        if (node == nullptr) {
            deleted = false;
            return nullptr;
        }

        if (key < node->key) {
            node->left = deleteNode (node->left, key, deleted);
        } else if ( key > node->key ) {
            node->right = deleteNode( node->right, key, deleted);
        } else {
            deleted = true;
            if (node->left == nullptr || node->right == nullptr) {
                AVLNode* temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            } else {
                AVLNode* temp = minValueNode(node->right );
                node->key = temp->key;
                bool dummy = false;
                node->right = deleteNode(node->right, temp->key, dummy);
            }
        }

        return rebalance( node );
    }

    void freeTree (AVLNode* node) {
        if (node == nullptr) return;
        freeTree(node->left);
        freeTree (node->right);
        delete node;
    }

public:
    AVLTree() : root( nullptr ) {}
    ~AVLTree () {
        freeTree(root);
    }

    int getTreeHeight() const {
        return getHeight(root);
    }

    bool insert( int key) {
        bool inserted = false;
        root = insertNode(root, key, inserted );
        return inserted;
    }

    bool search (int key) const {
        AVLNode* current = root;
        while ( current != nullptr ) {
            if (key == current->key) return true;
            if (key < current->key) current = current->left;
            else current = current->right;
        }
        return false;
    }

    int searchWithSteps(int key, bool& found ) const {
        int steps = 0;
        AVLNode* current = root;
        while (current != nullptr) {
            steps++;
            if ( key == current->key ) {
                found = true;
                return steps;
            }
            if (key < current->key) current = current->left;
            else current = current->right;
        }
        found = false;
        return steps;
    }

    bool deleteKey (int key) {
        bool deleted = false;
        root = deleteNode(root, key, deleted);
        return deleted;
    }
};

#endif