#include <iostream>
#include <queue>
using namespace std;

class Node {
public:
    int data;
    Node *left, *right;
    Node(int val) : data(val), left(NULL), right(NULL) {}
};

class BST {
public:
    Node* root = NULL;

    void insert(int val) {
        Node* newNode = new Node(val);
        if (!root) { root = newNode; return; }
        Node* cur = root;
        while (true) {
            if (val == cur->data) {
                cout << "⚠️ Duplicate value ignored: " << val << endl;
                delete newNode; // Avoid memory leak
                return;
            }
            if (val < cur->data) {
                if (!cur->left) { cur->left = newNode; break; }
                cur = cur->left;
            } else {
                if (!cur->right) { cur->right = newNode; break; }
                cur = cur->right;
            }
        }
    }
    

    void search(int val) {
        Node* cur = root;
        int level = 0;
        while (cur) {
            if (cur->data == val) {
                cout << "✅ Found at level " << level << endl;
                return;
            }
            cur = (val < cur->data) ? cur->left : cur->right;
            level++;
        }
        cout << "❌ Not Found\n";
    }

    void minValue() {
        if (!root) { cout << "Tree is empty.\n"; return; }
        Node* cur = root;
        while (cur->left) cur = cur->left;
        cout << "Minimum Value: " << cur->data << endl;
    }

    void levelOrder() {
        if (!root) { cout << "Tree is empty.\n"; return; }
        queue<Node*> q; q.push(root);
        while (!q.empty()) {
            Node* temp = q.front(); q.pop();
            cout << temp->data << " ";
            if (temp->left) q.push(temp->left);
            if (temp->right) q.push(temp->right);
        }
        cout << endl;
    }

    int height(Node* node) {
        if (!node) return 0;
        return 1 + max(height(node->left), height(node->right));
    }

    void mirror(Node* node) {
        if (!node) return;
        swap(node->left, node->right);
        mirror(node->left);
        mirror(node->right);
    }

    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }
};

int main() {
    BST tree;
    int ch, val, n;

    while (true) {
        cout << "\n1.Insert 2.Search 3.Min 4.Level 5.Height 6.Mirror 7.Inorder 8.Exit\nChoose: ";
        cin >> ch;
        switch (ch) {
            case 1:
                cout << "How many? "; cin >> n;
                while (n--) { cin >> val; tree.insert(val); }
                break;
            case 2: cin >> val; tree.search(val); break;
            case 3: tree.minValue(); break;
            case 4: tree.levelOrder(); break;
            case 5: cout << "Height: " << tree.height(tree.root) << endl; break;
            case 6: tree.mirror(tree.root); cout << "Mirrored Level Order: "; tree.levelOrder(); break;
            case 7: tree.inorder(tree.root); cout << endl; break;
            case 8: return 0;
            default: cout << "Invalid\n";
        }
    }
}
