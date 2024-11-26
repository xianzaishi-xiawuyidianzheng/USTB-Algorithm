#include <iostream>
#include <vector>
#include<unordered_set>
#include <limits>
#include<algorithm>
#include<stdio.h>

using namespace std;
const unsigned int MAX = numeric_limits<unsigned int>::max();

struct RBTreeNode {
    unsigned int key;
    bool isRed;
    RBTreeNode *left;
    RBTreeNode *right;
    RBTreeNode *parent;

    RBTreeNode(unsigned int k) : key(k), isRed(true), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RBTree {
private:
    RBTreeNode *root;

    void rotateLeft(RBTreeNode *x) {
        RBTreeNode *y = x->right;
        x->right = y->left;
        if (y->left!= nullptr) {
            y->left->parent = x;
        }
        y->parent = x->parent;
        if (x->parent == nullptr) {
            root = y;
        } else if (x == x->parent->left) {
            x->parent->left = y;
        } else {
            x->parent->right = y;
        }
        y->left = x;
        x->parent = y;
    }

    void rotateRight(RBTreeNode *y) {
        RBTreeNode *x = y->left;
        y->left = x->right;
        if (x->right!= nullptr) {
            x->right->parent = y;
        }
        x->parent = y->parent;
        if (y->parent == nullptr) {
            root = x;
        } else if (y == y->parent->left) {
            y->parent->left = x;
        } else {
            y->parent->right = x;
        }
        x->right = y;
        y->parent = x;
    }

    void fixInsert(RBTreeNode *z) {
        while (z!= root && z->parent->isRed) {
            if (z->parent == z->parent->parent->left) {
                RBTreeNode *y = z->parent->parent->right;
                if (y!= nullptr && y->isRed) {
                    z->parent->isRed = false;
                    y->isRed = false;
                    z->parent->parent->isRed = true;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    z->parent->isRed = false;
                    z->parent->parent->isRed = true;
                    rotateRight(z->parent->parent);
                }
            } else {
                RBTreeNode *y = z->parent->parent->left;
                if (y!= nullptr && y->isRed) {
                    z->parent->isRed = false;
                    y->isRed = false;
                    z->parent->parent->isRed = true;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->isRed = false;
                    z->parent->parent->isRed = true;
                    rotateLeft(z->parent->parent);
                }
            }
        }
        root->isRed = false;
    }

    void transplant(RBTreeNode *u, RBTreeNode *v) {
        if (u->parent == nullptr) {
            root = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        if (v!= nullptr) {
            v->parent = u->parent;
        }
    }

    RBTreeNode *minimum(RBTreeNode *x) {
        while (x->left!= nullptr) {
            x = x->left;
        }
        return x;
    }

    void fixDelete(RBTreeNode *x) {
        if (x == nullptr) return;
        while (x!= root &&!x->isRed) {
            if (x == x->parent->left) {
                RBTreeNode *w = x->parent->right;
                if (w->isRed) {
                    w->isRed = false;
                    x->parent->isRed = true;
                    rotateLeft(x->parent);
                    w = x->parent->right;
                }
                if (!w->left->isRed &&!w->right->isRed) {
                    w->isRed = true;
                    x = x->parent;
                } else {
                    if (!w->right->isRed) {
                        w->left->isRed = false;
                        w->isRed = true;
                        rotateRight(w);
                        w = x->parent->right;
                    }
                    w->isRed = x->parent->isRed;
                    x->parent->isRed = false;
                    w->right->isRed = false;
                    rotateLeft(x->parent);
                    x = root;
                }
            } else {
                RBTreeNode *w = x->parent->left;
                if (w->isRed) {
                    w->isRed = false;
                    x->parent->isRed = true;
                    rotateRight(x->parent);
                    w = x->parent->left;
                }
                if (!w->right->isRed &&!w->left->isRed) {
                    w->isRed = true;
                    x = x->parent;
                } else {
                    if (!w->left->isRed) {
                        w->right->isRed = false;
                        w->isRed = true;
                        rotateLeft(w);
                        w = x->parent->left;
                    }
                    w->isRed = x->parent->isRed;
                    x->parent->isRed = false;
                    w->left->isRed = false;
                    rotateRight(x->parent);
                    x = root;
                }
            }
        }
        x->isRed = false;
    }

public:
    RBTree() : root(nullptr) {}

    void insert(unsigned int key) {
        RBTreeNode *z = new RBTreeNode(key);
        RBTreeNode *y = nullptr;
        RBTreeNode *x = root;
        while (x!= nullptr) {
            y = x;
            if(x->key==key){delete z;return;}
            if (z->key < x->key) {
                x = x->left;
            } else {
                x = x->right;
            }
        }
        z->parent = y;
        if (y == nullptr) {
            root = z;
        } else if (z->key < y->key) {
            y->left = z;
        } else {
            y->right = z;
        }
        fixInsert(z);
    }

    void deleteNode(unsigned int key) {
        RBTreeNode *z = root;
        while (z!= nullptr && z->key!= key) {
            if (key < z->key)
                z = z->left;
            else
                z = z->right;
        }
        if (z == nullptr)
            return;
        RBTreeNode *y = z;
        bool yOriginalColor = y->isRed;
        RBTreeNode *x;
        if (z->left == nullptr) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == nullptr) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            yOriginalColor = y->isRed;
            x = y->right;
            if (y->parent == z) {
                if (x!= nullptr)
                    x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->isRed = z->isRed;
        }
        if (yOriginalColor == 0)
            fixDelete(x);
        delete z;
    }

    unsigned int find(unsigned int key,unsigned int isMin=1) {
        RBTreeNode *x = root;
        if(x==nullptr)return 1;
        unsigned int result_min=1;
        unsigned int result_max=MAX;
        while (x!= nullptr ) {
            if (key < x->key) {
                result_max=x->key;
                x = x->left;
            } else {
                result_min=x->key;
                x = x->right;
            }
        }
        if(isMin)return result_min;
        else return result_max;
    }

    void printInorder() {
        if (root == nullptr) {
            return;
        }
        printInorder(root);
        printf("\n");
    }

    void printInorder(RBTreeNode *node) {
        if (node->left!= nullptr) {
            printInorder(node->left);
        }
        //cout << node->key << " ";
        printf("%u ",node->key);
        if (node->right!= nullptr) {
            printInorder(node->right);
        }
    }
};

int main() {
    //std::ios::sync_with_stdio(false);
    unsigned int n, m;
    //cin >> n >> m;
    scanf("%u %u",&n,&m);
    RBTree rbTree;
    for (unsigned int i = 0; i < n; i++) {
        unsigned int num;
        //cin >> num;
        scanf("%u",&num);
        rbTree.insert(num);
    }
    for (unsigned int i = 0; i < m; i++) {
        unsigned int op, q;
        //cin >> op ;
        scanf("%u",&op);
        if (op == 0) {
            //cin>>q;
            scanf("%u",&q);
            for (unsigned int j = 0; j < q; j++) {
                unsigned int key;
                //cin >> key;
                scanf("%u",&key);
                unsigned int found = rbTree.find(key);
                //cout << found << " ";
                printf("%u ",found);
            }
            printf("\n");
        } else if (op == 1) {
            //cin>>q;
            scanf("%u",&q);
            for (unsigned int j = 0; j < q; j++) {
                unsigned int num;
                //cin >> num;
                scanf("%u",&num);
                rbTree.insert(num);
            }
        } else if (op == 2) {
            //cin>>q;
            scanf("%u",&q);
            vector<unsigned int>ans;
            unsigned int key;
            for (unsigned int j = 0; j < q; j++) {
                //cin>>key;
                scanf("%u",&key);
                unsigned int found=rbTree.find(key,0);
                if(found!=MAX)ans.push_back(found);
            }
            //unordered_set<unsigned int> ans(pre_ans.begin(), pre_ans.end());
            for (unsigned int i: ans) {
                rbTree.deleteNode(i);
            }
           
        } else if (op == 3) {
            rbTree.printInorder();
        }
    }
    return 0;
}