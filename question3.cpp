Assignment2/question3.cpp
#include <iostream>
using namespace std;

struct Node {
    int key;
    int size;
    Node* left;
    Node* right;

    Node(int x) {
        key = x;
        size = 1;
        left = nullptr;
        right = nullptr;
    }
};

int getSize(Node* root) {
    return (root == nullptr) ? 0 : root->size;
}

// INSERT(x)
Node* insert(Node* root, int x) {
    if (root == nullptr) {
        return new Node(x);
    }

    if (x < root->key) {
        root->left = insert(root->left, x);
    } else {
        root->right = insert(root->right, x);
    }

    root->size = 1 + getSize(root->left)
                   + getSize(root->right);

    return root;
}

int rankQuery(Node* root, int x) {
    int result = 0;

    while (root != nullptr) {
        if (x < root->key) {
            root = root->left;
        } else {
            result += getSize(root->left) + 1;
            root = root->right;
        }
    }

    return result;
}

void inorder(Node* root) {
    if (root == nullptr) return;

    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main() {
    Node* root = nullptr;

    int n;
    cout << "Enter number of keys: ";
    cin >> n;

    cout << "Enter keys: ";
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        root = insert(root, x);
    }

    cout << "BST in sorted order: ";
    inorder(root);
    cout << "\n";

    int q;
    cout << "Enter number of rank queries: ";
    cin >> q;

    while (q--) {
        int x;
        cout << "Enter x: ";
        cin >> x;

        cout << "RANK(" << x << ") = "
             << rankQuery(root, x) << "\n";
    }

    return 0;
}