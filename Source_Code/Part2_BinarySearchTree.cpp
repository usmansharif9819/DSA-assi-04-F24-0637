#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int value) : key(value), left(nullptr), right(nullptr) {}
};

class BST {
    Node* root;

    Node* insert(Node* node, int value) {
        if (!node) return new Node(value);
        if (value < node->key) node->left = insert(node->left, value);
        else if (value > node->key) node->right = insert(node->right, value);
        return node;
    }
    void inorder(Node* n) const {
        if (!n) return;
        inorder(n->left); cout << n->key << ' '; inorder(n->right);
    }
    void preorder(Node* n) const {
        if (!n) return;
        cout << n->key << ' '; preorder(n->left); preorder(n->right);
    }
    void postorder(Node* n) const {
        if (!n) return;
        postorder(n->left); postorder(n->right); cout << n->key << ' ';
    }
    int height(Node* n) const {
        if (!n) return -1;
        return 1 + max(height(n->left), height(n->right));
    }
    Node* minimum(Node* n) const {
        while (n && n->left) n = n->left;
        return n;
    }
    Node* erase(Node* n, int value) {
        if (!n) return nullptr;
        if (value < n->key) n->left = erase(n->left, value);
        else if (value > n->key) n->right = erase(n->right, value);
        else {
            if (!n->left) {
                Node* r = n->right; delete n; return r;
            }
            if (!n->right) {
                Node* l = n->left; delete n; return l;
            }
            Node* successor = minimum(n->right);
            n->key = successor->key;
            n->right = erase(n->right, successor->key);
        }
        return n;
    }
    bool contains(Node* n, int value) const {
        if (!n) return false;
        if (n->key == value) return true;
        return value < n->key ? contains(n->left, value) : contains(n->right, value);
    }
    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left); destroy(n->right); delete n;
    }
public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }
    void insert(int v) { root = insert(root, v); }
    void displayTraversals() const {
        cout << "Inorder: "; inorder(root);
        cout << "\nPreorder: "; preorder(root);
        cout << "\nPostorder: "; postorder(root);
        cout << "\nHeight (edges): " << height(root) << '\n';
    }
    void showMinMax() const {
        Node* mn = minimum(root);
        Node* mx = root;
        while (mx && mx->right) mx = mx->right;
        if (mn && mx) cout << "Smallest: " << mn->key << "\nLargest: " << mx->key << '\n';
    }
    bool search(int v) const { return contains(root, v); }
    void deleteKey(int v) { root = erase(root, v); }
};

int main() {
    cout << "DSA ASSIGNMENT 4 - PART 2\nRoll: F24-0637\n";
    int keys[10];
    BST tree;
    for (int i = 0; i < 10; ++i) {
        keys[i] = (37 + 13 * i) % 100;
        cout << "key_" << i << " = " << keys[i] << '\n';
        tree.insert(keys[i]);
    }
    cout << "\nBST results before deleting root:\n";
    tree.displayTraversals();
    tree.showMinMax();
    cout << "Search key_5 (" << keys[5] << "): "
         << (tree.search(keys[5]) ? "FOUND" : "NOT FOUND") << '\n';
    cout << "\nDelete root key_0 = " << keys[0]
         << " (using inorder successor).\n";
    tree.deleteKey(keys[0]);
    cout << "Updated ";
    tree.displayTraversals();
    return 0;
}
