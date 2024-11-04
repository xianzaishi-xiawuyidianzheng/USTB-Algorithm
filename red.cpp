#include <iostream>
#include <vector>

using namespace std;

struct RBTreeNode {
    int key;
    bool isRed;
    RBTreeNode *left;
    RBTreeNode *right;
    RBTreeNode *parent;

    RBTreeNode(int k) : key(k), isRed(true), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RBTree {
private:
    RBTreeNode *root;   //根节点
    //左旋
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
    //右旋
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
    //插入修正
    void fixInsert(RBTreeNode *z) {
        while (z!= root && z->parent->isRed) {//父节点为红才进行修正
            if (z->parent == z->parent->parent->left) {
                RBTreeNode *y = z->parent->parent->right;
                if (y!= nullptr && y->isRed) {//叔叔节点为红色
                    z->parent->isRed = false;
                    y->isRed = false;
                    z->parent->parent->isRed = true;
                    z = z->parent->parent;
                } else {//叔叔节点为黑或不存在
                    //LR型
                    if (z == z->parent->right) {
                        z->isRed=0;
                        z->parent->parent->isRed = 1;
                        z=z->parent;
                        rotateLeft(z);
                        rotateRight(z->parent->parent);
                    }
                    //LL型
                    else{
                        z->parent->isRed=0;
                        z->parent->parent->isRed = 1;
                        rotateRight(z->parent->parent);
                    }
                }
            } else {
                RBTreeNode *y = z->parent->parent->left;
                if (y!= nullptr && y->isRed) {
                    z->parent->isRed = false;
                    y->isRed = false;
                    z->parent->parent->isRed = true;
                    z = z->parent->parent;
                } else {//叔叔节点为黑或不存在
                    //RL型
                    if (z == z->parent->right) {
                        z->isRed=0;
                        z->parent->parent->isRed = 1;
                        z=z->parent;
                        rotateRight(z);
                        rotateLeft(z->parent->parent);
                    }
                    //LL型
                    else{
                        z->parent->isRed=0;
                        z->parent->parent->isRed = 1;
                        rotateLeft(z->parent->parent);
                    }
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
    //删除修正
    void fixDelete(RBTreeNode *x) {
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
    //插入新节点
    void insert(int key) {
        RBTreeNode *z = new RBTreeNode(key);
        RBTreeNode *y = nullptr;
        RBTreeNode *x = root;
        while (x!= nullptr) {
            y = x;  //保存父节点
            if(z->key==x->key)return;
            if (z->key < x->key) {
                x = x->left;
            } else {
                x = x->right;
            }
        }
        z->parent = y;  //给新结点链接父节点
        if (y == nullptr) {//若父节点为空 则设为根节点
            root = z;
            root->isRed=0;
            return ;
        } else if (z->key < y->key) {//判断为左孩子还是右孩子
            y->left = z;
        } else {
            y->right = z;
        }
        //双红修正
        fixInsert(z);
    }
    //删除
    void deleteNode(int key) {
        RBTreeNode *z = root;
        while (z!= nullptr && z->key!= key) {
            if (key < z->key) {
                z = z->left;
            } else {
                z = z->right;
            }
        }
        if (z == nullptr) {
            return;
        }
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
        if (!yOriginalColor) {
            fixDelete(x);
        }
        delete z;
    }
    //查找
    int find(int key) {
        RBTreeNode *x = root;
        int result=1;
        while (x!= nullptr ) {
            if(key==x->key)return key;
            if (key > x->key) {
                result=x->key;
                x = x->right;
            } else {
                x = x->left;
            }
        }
        return result;
    }

    void printInorder() {
        if (root == nullptr) {
            return;
        }
        printInorder(root);
        cout << endl;
    }

    void printInorder(RBTreeNode *node) {
        if (node->left!= nullptr) {
            printInorder(node->left);
        }
        cout << node->key << " ";
        if (node->right!= nullptr) {
            printInorder(node->right);
        }
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    RBTree rbTree;
    for (int i = 0; i < n; i++) {
        int num;
        cin >> num;
        rbTree.insert(num);
    }
    for (int i = 0; i < m; i++) {
        int op, q;
        cin >> op ;
        if (op == 0){
            cin>>q;
            for (int j = 0; j < q; j++) {
                int key;
                cin >> key;
                int found = rbTree.find(key);
                cout << found <<" ";
            }
            cout<<endl;
        } else if (op == 1) {
            cin>>q;
            for (int j = 0; j < q; j++) {
                int num;
                cin >> num;
                rbTree.insert(num);
            }
        } else if (op == 2) {
            cin>>q;
            for (int j = 0; j < q; j++) {
                int num;
                cin >> num;
                rbTree.deleteNode(num);
            }
        } else if (op == 3) {
            rbTree.printInorder();
        }
    }
    return 0;
}