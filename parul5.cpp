#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    bool isThreaded;

    Node(int val) {
        data = val;
        left = right = nullptr;
        isThreaded = false;
    }
};

// Helper function to create threads using reverse in-order traversal
void createThreads(Node* root, Node*& prev) {
    if (!root) return;

    // Traverse right subtree first
    createThreads(root->right, prev);

    // If right child is NULL, create thread to in-order successor (prev)
    if (!root->right) {
        root->right = prev;
        root->isThreaded = true;
    }

    // Update previous node
    prev = root;

    // Traverse left subtree
    createThreads(root->left, prev);
}

// In-order traversal using threads
void inorderTraversal(Node* root) {
    Node* curr = root;

    // Go to the leftmost node
    while (curr && curr->left)
        curr = curr->left;

    // Traverse using threads
    while (curr) {
        cout << curr->data << " ";

        // If threaded, follow the thread
        if (curr->isThreaded)
            curr = curr->right;
        else {
            // Otherwise, go to leftmost in right subtree
            curr = curr->right;
            while (curr && curr->left)
                curr = curr->left;
        }
    }
}

int main() {
    Node* root = new Node(6);
    root->left = new Node(3);
    root->right = new Node(8);
    root->left->left = new Node(1);
    root->left->right = new Node(5);
    root->right->left = new Node(7);
    root->right->right = new Node(11);

    Node* prev = nullptr;
    createThreads(root, prev);

    cout << "In-order Traversal using threads: ";
    inorderTraversal(root);

    return 0;
}
