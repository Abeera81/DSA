#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Node {
    int key, height;
    Node *left, *right;
    Node(int k) : key(k), height(1), left(NULL), right(NULL) {}
};

int height(Node* n) { return n ? n->height : 0; }
int balance(Node* n) { return n ? height(n->left) - height(n->right) : 0; }
void update(Node* n) { n->height = 1 + max(height(n->left), height(n->right)); }

Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}

Node* rebalance(Node* n) {
    update(n);
    int b = balance(n);
    if (b > 1) {
        if (balance(n->left) < 0) n->left = rotateLeft(n->left);
        cout << "  Rotation at " << n->key << endl;
        return rotateRight(n);
    }
    if (b < -1) {
        if (balance(n->right) > 0) n->right = rotateRight(n->right);
        cout << "  Rotation at " << n->key << endl;
        return rotateLeft(n);
    }
    return n;
}

Node* insert(Node* n, int key) {
    if (!n) return new Node(key);
    if (key < n->key) n->left = insert(n->left, key);
    else if (key > n->key) n->right = insert(n->right, key);
    else return n;
    return rebalance(n);
}

Node* remove(Node* n, int key) {
    if (!n) return NULL;
    if (key < n->key) n->left = remove(n->left, key);
    else if (key > n->key) n->right = remove(n->right, key);
    else {
        if (!n->left || !n->right) {
            Node* child = n->left ? n->left : n->right;
            delete n;
            return child;
        }
        Node* next = n->right;
        while (next->left) next = next->left;
        n->key = next->key;
        n->right = remove(n->right, next->key);
    }
    return rebalance(n);
}

void printTree(Node* n, int depth) {
    if (!n) return;
    printTree(n->right, depth + 1);
    cout << string(depth * 6, ' ') << n->key << endl;
    printTree(n->left, depth + 1);
}

void showTree(Node* root) {
    cout << "Tree (sideways, root on the left):" << endl;
    if (root) printTree(root, 0);
    else cout << "  [empty]" << endl;
}

void inorder(Node* n, vector<int>& out) {
    if (!n) return;
    inorder(n->left, out);
    out.push_back(n->key);
    inorder(n->right, out);
}

vector<int> topK(Node* root, int k, int criteria) {
    vector<int> all, result;
    inorder(root, all);
    int size = all.size();
    for (int i = 0; i < k && i < size; i++)
        result.push_back(criteria == 2 ? all[i] : all[size - 1 - i]);
    return result;
}

int getCriteria() {
    int c;
    cout << "Criteria: 1) Maximum  2) Minimum  3) Sum of top k largest: ";
    cin >> c;
    return (c < 1 || c > 3) ? 1 : c;
}

int main() {
    Node* root = NULL;
    int choice;
    while (true) {
        cout << "\n1. Insert  2. Query top k  3. Delete top k  4. Print  0. Exit\nChoice: ";
        if (!(cin >> choice) || choice == 0) break;

        if (choice == 1) {
            int n, value;
            cout << "How many elements? ";
            cin >> n;
            for (int i = 1; i <= n; i++) {
                cout << "Enter element " << i << ": ";
                cin >> value;
                cout << "Inserting " << value << endl;
                root = insert(root, value);
                showTree(root);
            }
        } else if (choice == 2 || choice == 3) {
            int k;
            cout << "Enter k: ";
            cin >> k;
            int c = getCriteria();
            vector<int> top = topK(root, k, c);
            if (top.empty()) cout << "Tree is empty." << endl;
            long long sum = 0;
            for (int x : top) sum += x;
            if (choice == 2) {
                cout << "Top elements: ";
                for (int x : top) cout << x << " ";
                if (c == 3) cout << "\nSum = " << sum;
                cout << endl;
            } else {
                for (int x : top) {
                    cout << "Deleting " << x << endl;
                    root = remove(root, x);
                    showTree(root);
                }
            }
        } else if (choice == 4) {
            showTree(root);
        }
    }
    return 0;
}
