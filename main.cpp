#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

enum Color {
    RED,
    BLACK
};

struct TNode {
    Color color;
    int key;
    TNode *left;
    TNode *right;
    TNode *p;
};

class RBTree {
public:
    RBTree() {
        nil = new TNode{BLACK, 0, nullptr, nullptr, nullptr};
        nil->left = nil;
        nil->right = nil;
        nil->p = nil;
        root = nil;
    }

    ~RBTree() {
        destroy(root);
        delete nil;
    }

    void insert(int key) {
        TNode *z = new TNode{RED, key, nil, nil, nil};
        TNode *y = nil;
        TNode *x = root;

        while (x != nil) {
            y = x;
            if (z->key < x->key) {
                x = x->left;
            } else {
                x = x->right;
            }
        }

        z->p = y;
        if (y == nil) {
            root = z;
        } else if (z->key < y->key) {
            y->left = z;
        } else {
            y->right = z;
        }

        insertFixup(z);
    }

    void writeNLR(const string &fileName) const {
        ofstream out(fileName);
        preorder(root, out);
    }

    void writeLNR(const string &fileName) const {
        ofstream out(fileName);
        inorder(root, out);
    }

    void writeLOT(const string &fileName) const {
        ofstream out(fileName);
        if (root == nil) {
            return;
        }

        queue<TNode *> q;
        q.push(root);
        while (!q.empty()) {
            TNode *node = q.front();
            q.pop();
            writeNode(out, node);

            if (node->left != nil) {
                q.push(node->left);
            }
            if (node->right != nil) {
                q.push(node->right);
            }
        }
    }

    const vector<int> &getCases() const {
        return fixupCases;
    }

private:
    TNode *root;
    TNode *nil;
    vector<int> fixupCases;

    void leftRotate(TNode *x) {
        TNode *y = x->right;
        x->right = y->left;
        if (y->left != nil) {
            y->left->p = x;
        }

        y->p = x->p;
        if (x->p == nil) {
            root = y;
        } else if (x == x->p->left) {
            x->p->left = y;
        } else {
            x->p->right = y;
        }

        y->left = x;
        x->p = y;
    }

    void rightRotate(TNode *y) {
        TNode *x = y->left;
        y->left = x->right;
        if (x->right != nil) {
            x->right->p = y;
        }

        x->p = y->p;
        if (y->p == nil) {
            root = x;
        } else if (y == y->p->right) {
            y->p->right = x;
        } else {
            y->p->left = x;
        }

        x->right = y;
        y->p = x;
    }

    void insertFixup(TNode *z) {
        while (z->p->color == RED) {
            if (z->p == z->p->p->left) {
                TNode *y = z->p->p->right;
                if (y->color == RED) {
                    // case 1: z's uncle is red.
                    fixupCases.push_back(1);
                    z->p->color = BLACK;
                    y->color = BLACK;
                    z->p->p->color = RED;
                    z = z->p->p;
                } else {
                    if (z == z->p->right) {
                        // case 2: z is a right child and its uncle is black.
                        fixupCases.push_back(2);
                        z = z->p;
                        leftRotate(z);
                    }
                    // case 3: z is a left child and its uncle is black.
                    fixupCases.push_back(3);
                    z->p->color = BLACK;
                    z->p->p->color = RED;
                    rightRotate(z->p->p);
                }
            } else {
                TNode *y = z->p->p->left;
                if (y->color == RED) {
                    // case 4: mirror of case 1.
                    fixupCases.push_back(4);
                    z->p->color = BLACK;
                    y->color = BLACK;
                    z->p->p->color = RED;
                    z = z->p->p;
                } else {
                    if (z == z->p->left) {
                        // case 5: mirror of case 2.
                        fixupCases.push_back(5);
                        z = z->p;
                        rightRotate(z);
                    }
                    // case 6: mirror of case 3.
                    fixupCases.push_back(6);
                    z->p->color = BLACK;
                    z->p->p->color = RED;
                    leftRotate(z->p->p);
                }
            }
        }
        root->color = BLACK;
    }

    void preorder(TNode *node, ofstream &out) const {
        if (node == nil) {
            return;
        }
        writeNode(out, node);
        preorder(node->left, out);
        preorder(node->right, out);
    }

    void inorder(TNode *node, ofstream &out) const {
        if (node == nil) {
            return;
        }
        inorder(node->left, out);
        writeNode(out, node);
        inorder(node->right, out);
    }

    void writeNode(ofstream &out, TNode *node) const {
        out << '(' << node->key << ", " << colorName(node->color) << ')' << '\n';
    }

    string colorName(Color color) const {
        return color == RED ? "red" : "black";
    }

    void destroy(TNode *node) {
        if (node == nil) {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
};

int main() {
    ifstream in("insert.txt");
    if (!in) {
        cerr << "Cannot open insert.txt" << endl;
        return 1;
    }

    int n;
    in >> n;

    RBTree tree;
    for (int i = 0; i < n; ++i) {
        int key;
        if (!(in >> key)) {
            cerr << "Input data count is less than expected" << endl;
            return 1;
        }
        tree.insert(key);
    }

    const vector<int> &cases = tree.getCases();
    for (size_t i = 0; i < cases.size(); ++i) {
        if (i > 0) {
            cout << ' ';
        }
        cout << cases[i];
    }
    cout << endl;

    tree.writeLNR("LNR.txt");
    tree.writeNLR("NLR.txt");
    tree.writeLOT("LOT.txt");

    return 0;
}
