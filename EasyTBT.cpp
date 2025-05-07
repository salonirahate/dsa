#include <iostream>
#include <queue>
using namespace std;

class Node {
public:
    char key;
    Node *left, *right;
    int l, r;

    Node(char data) {
        key = data;
        left = right = NULL;
        l = r = 0; // By default, threads
    }

    Node() {
        key = '-';
        left = right = NULL;
        l = r = 0;
    }
};

class ThreadedBT {
public:
    Node *root, *head;

    ThreadedBT() {
        head = new Node();     // dummy node
        head->left = head;
        head->right = head;
        head->r = 1;           // right thread pointing to itself
        root = NULL;
    }

    void insert(char data) {
        Node *newNode = new Node(data);

        if (root == NULL) {
            root = newNode;
            root->left = head;
            root->right = head;
            head->left = root;
            head->l = 1;
            return;
        }

        Node *curr = root;
        while (true) {
            if (data < curr->key) {
                if (curr->l == 0) {
                    newNode->left = curr->left;
                    newNode->right = curr;
                    curr->left = newNode;
                    curr->l = 1;
                    return;
                }
                curr = curr->left;
            } else {
                if (curr->r == 0) {
                    newNode->right = curr->right;
                    newNode->left = curr;
                    curr->right = newNode;
                    curr->r = 1;
                    return;
                }
                curr = curr->right;
            }
        }
    }

    void BFS() {
        if (root == NULL) return;
        queue<Node*> q;
        q.push(root);
        q.push(NULL);

        while (!q.empty()) {
            Node *curr = q.front();
            q.pop();

            if (curr == NULL) {
                cout << "\n";
                if (!q.empty()) q.push(NULL);
                continue;
            }

            cout << curr->key << " ";
            if (curr->l == 1) q.push(curr->left);
            if (curr->r == 1) q.push(curr->right);
        }
    }

    Node* getSuccessor(Node* ptr) {
        Node* succ = ptr->right;
        if (ptr->r == 1) {
            while (succ->l == 1)
                succ = succ->left;
        }
        return succ;
    }

    void inorder() {
        Node *curr = head;
        while (true) {
            curr = getSuccessor(curr);
            if (curr == head) break;
            cout << curr->key << " ";
        }
        cout << "\n";
    }
};

int main() {
    ThreadedBT tree;
    char data;

    cout << "Enter 9 characters to insert in Threaded Binary Tree:\n";
    for (int i = 0; i < 9; ++i) {
        cout << "Enter character: ";
        cin >> data;
        tree.insert(data);
    }

    cout << "\nLevel Order Traversal (BFS):\n";
    tree.BFS();

    cout << "\nInorder Traversal (using threads):\n";
    tree.inorder();

    return 0;
}
