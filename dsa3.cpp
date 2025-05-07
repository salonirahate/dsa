#include<iostream>
using namespace std;

class Node
{
    public:
    int data;
    Node* left, * right;
    
    Node(int data)
    {
        this -> data = data;
        left = nullptr;
        right = nullptr;
    }
};

Node* root = nullptr;

class BST
{
    public:
    
    
    int getHeight(Node* node)
    {
        if(node == nullptr)
        {
            return 0;
        }
        int leftHeight = getHeight(node -> left);
        int rightHeight = getHeight(node -> right);
        return max(leftHeight, rightHeight) + 1;
    }
    
    void insert(int value)
    {
        if(root == nullptr)
        {
            root = new Node(value);
            return;
        }
        Node* temp = root;
        
        while(true)
        {
            if(value < temp -> data)
            {
                if(temp -> left == nullptr)
                {
                    temp -> left = new Node(value);
                    return;
                }
                else
                {
                    temp = temp -> left;
                }
            }
            else
            {
                if(temp -> right == nullptr)
                {
                    temp -> right = new Node(value);
                    return;
                }
                else
                {
                    temp = temp -> right;
                }
            }
        }
    }
    
    int minValue()
    {
        if(root == nullptr)
        {
            return -1;
        }
        Node* temp = root;
        while(temp != nullptr)
        {
            temp = temp -> left;
        }
        return temp -> data;
    }
    
    bool search(int value)
    {
        Node* temp = root;
        while(temp != nullptr)
        {
            if(temp -> data == value)
            {
                return true;
            }
            else if(value > temp -> data)
            {
                temp = temp -> right;
            }
            else
            {
                temp = temp -> left;
            }
        }
        return false;
    }
    
    void swapTree(Node* node)
    {
        if(node == nullptr)
        {
            return;
        }
        swap(node -> left, node -> right);
        swapTree(node-> left);
        swapTree(node -> right);
    }
    
    void inorder(Node* node)
    {
        if(node == nullptr)
        {
            return;
        }
        inorder(node -> left);
        cout << node -> data << " ";
        inorder(node -> right);
    }
};

int main()
{
    int ch, d, key;
    BST tree;
    while(true)
    {
        cout << "\n ---------------Menu--------------";
        cout << "\n1. Insert";
        cout << "\n2. Search";
        cout << "\n3. Longest path";
        cout << "\n4. Swap";
        cout << "\n5. Min value";
        cout << "\n6. Inorder traversal";
        cout << "\n7. Exit\n";
        
        cout << "Enter your choice: ";
        cin >> ch;
        
        switch(ch)
        {
            case 1:
            
            cout << "Enter data: ";
            cin >> d;
            tree.insert(d);
            break;
            
            
            case 2:
            
            cout << "Enter key to search: ";
            cin >> key;
            tree.search(key);
            break;
            
            
            case 3:
            tree.getHeight(root);
            break;
            
            
            case 4:
            tree.swapTree(root);
            break;
            
            case 5:
            tree.minValue();
            break;
            
            case 6:
            tree.inorder(root);
            break;
            
            case 7:
            return 0;
            
            default:
            cout << "Invalid choice";
            break;
        }
        
    }
    
    return 0;
}    


// #include <iostream>
// using namespace std;

// struct Node {
//     int data;
//     Node *left, *right;
//     Node(int val) {
//         data = val;
//         left = right = NULL;
//     }
// };

// Node* insert(Node* root, int key) {
//     if (!root) return new Node(key);
//     if (key < root->data)
//         root->left = insert(root->left, key);
//     else
//         root->right = insert(root->right, key);
//     return root;
// }

// void inorder(Node* root) {
//     if (root) {
//         inorder(root->left);
//         cout << root->data << " ";
//         inorder(root->right);
//     }
// }

// int main() {
//     Node* root = NULL;
//     int n, val;
//     cout << "Enter number of nodes: ";
//     cin >> n;
//     for(int i = 0; i < n; i++) {
//         cin >> val;
//         root = insert(root, val);
//     }

//     cout << "Inorder Traversal: ";
//     inorder(root);
// }


// #include <iostream>
// #include <vector>
// using namespace std;

// void dfs(int node, vector<vector<int>>& graph, vector<bool>& visited) {
//     visited[node] = true;
//     cout << node << " ";
//     for (int neighbor : graph[node]) {
//         if (!visited[neighbor])
//             dfs(neighbor, graph, visited);
//     }
// }

// int main() {
//     int n = 5; // 5 nodes
//     vector<vector<int>> graph(n);

//     // Creating a simple undirected graph
//     graph[0] = {1, 2};
//     graph[1] = {0, 3};
//     graph[2] = {0, 4};
//     graph[3] = {1};
//     graph[4] = {2};

//     vector<bool> visited(n, false);
//     cout << "DFS starting from node 0: ";
//     dfs(0, graph, visited);
// }



