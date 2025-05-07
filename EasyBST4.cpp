// #include <iostream>
// #include <string>
// using namespace std;

// class Node {
// public:
//     string keyword, meaning;
//     Node* left;
//     Node* right;

//     Node(string k, string m) {
//         keyword = k;
//         meaning = m;
//         left = right = NULL;
//     }
// };

// class BST {
//     Node* root;

//     // Helper functions
//     Node* insert(Node* root, string k, string m) {
//         if (root == NULL)
//             return new Node(k, m);

//         if (k < root->keyword)
//             root->left = insert(root->left, k, m);
//         else if (k > root->keyword)
//             root->right = insert(root->right, k, m);
//         else
//             cout << "Keyword already exists!\n";

//         return root;
//     }

//     Node* findMin(Node* root) {
//         while (root->left)
//             root = root->left;
//         return root;
//     }

//     Node* deleteNode(Node* root, string k) {
//         if (root == NULL)
//             return root;

//         if (k < root->keyword)
//             root->left = deleteNode(root->left, k);
//         else if (k > root->keyword)
//             root->right = deleteNode(root->right, k);
//         else {
//             if (root->left == NULL) {
//                 Node* temp = root->right;
//                 delete root;
//                 return temp;
//             } else if (root->right == NULL) {
//                 Node* temp = root->left;
//                 delete root;
//                 return temp;
//             }
//             Node* temp = findMin(root->right);
//             root->keyword = temp->keyword;
//             root->meaning = temp->meaning;
//             root->right = deleteNode(root->right, temp->keyword);
//         }
//         return root;
//     }

//     void inorder(Node* root) {
//         if (root) {
//             inorder(root->left);
//             cout << root->keyword << " : " << root->meaning << endl;
//             inorder(root->right);
//         }
//     }

//     void reverseInorder(Node* root) {
//         if (root) {
//             reverseInorder(root->right);
//             cout << root->keyword << " : " << root->meaning << endl;
//             reverseInorder(root->left);
//         }
//     }

//     Node* update(Node* root, string k, string newMeaning) {
//         if (root == NULL)
//             return NULL;

//         if (k < root->keyword)
//             root->left = update(root->left, k, newMeaning);
//         else if (k > root->keyword)
//             root->right = update(root->right, k, newMeaning);
//         else
//             root->meaning = newMeaning;

//         return root;
//     }

//     int search(Node* root, string k, int& comparisons) {
//         comparisons++;
//         if (root == NULL)
//             return 0;

//         if (k == root->keyword)
//             return 1;
//         else if (k < root->keyword)
//             return search(root->left, k, comparisons);
//         else
//             return search(root->right, k, comparisons);
//     }

//     int maxComparisons(Node* root) {
//         if (root == NULL)
//             return 0;
//         return 1 + max(maxComparisons(root->left), maxComparisons(root->right));
//     }

// public:
//     BST() {
//         root = NULL;
//     }

//     void addKeyword(string k, string m) {
//         root = insert(root, k, m);
//     }

//     void deleteKeyword(string k) {
//         root = deleteNode(root, k);
//     }

//     void updateKeyword(string k, string newMeaning) {
//         root = update(root, k, newMeaning);
//     }

//     void displayAscending() {
//         cout << "\nDictionary in Ascending Order:\n";
//         inorder(root);
//     }

//     void displayDescending() {
//         cout << "\nDictionary in Descending Order:\n";
//         reverseInorder(root);
//     }

//     void searchKeyword(string k) {
//         int comparisons = 0;
//         if (search(root, k, comparisons))
//             cout << "Keyword found! Comparisons: " << comparisons << endl;
//         else
//             cout << "Keyword not found! Comparisons: " << comparisons << endl;
//     }

//     void findMaxComparisons() {
//         cout << "Maximum comparisons (Height of BST): " << maxComparisons(root) << endl;
//     }
// };

// // ---------- MAIN FUNCTION ----------
// int main() {
//     BST dict;
//     int choice;
//     string keyword, meaning;

//     do {
//         cout << "\n--- Dictionary Menu ---\n";
//         cout << "1. Add Keyword\n2. Delete Keyword\n3. Update Keyword\n";
//         cout << "4. Display Ascending\n5. Display Descending\n";
//         cout << "6. Search Keyword\n7. Max Comparisons\n0. Exit\n";
//         cout << "Enter your choice: ";
//         cin >> choice;

//         switch (choice) {
//         case 1:
//             cout << "Enter keyword and meaning: ";
//             cin >> keyword;
//             cin.ignore();
//             getline(cin, meaning);
//             dict.addKeyword(keyword, meaning);
//             break;
//         case 2:
//             cout << "Enter keyword to delete: ";
//             cin >> keyword;
//             dict.deleteKeyword(keyword);
//             break;
//         case 3:
//             cout << "Enter keyword to update: ";
//             cin >> keyword;
//             cin.ignore();
//             cout << "Enter new meaning: ";
//             getline(cin, meaning);
//             dict.updateKeyword(keyword, meaning);
//             break;
//         case 4:
//             dict.displayAscending();
//             break;
//         case 5:
//             dict.displayDescending();
//             break;
//         case 6:
//             cout << "Enter keyword to search: ";
//             cin >> keyword;
//             dict.searchKeyword(keyword);
//             break;
//         case 7:
//             dict.findMaxComparisons();
//             break;
//         case 0:
//             cout << "Exiting...\n";
//             break;
//         default:
//             cout << "Invalid choice!\n";
//         }
//     } while (choice != 0);

//     return 0;
// }
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string key, meaning;
    Node* left = nullptr;
    Node* right = nullptr;
    Node(string k, string m) : key(k), meaning(m) {}
};

class BST {
    Node* root = nullptr;

    Node* insert(Node* r, string k, string m) {
        if (!r) return new Node(k, m);
        if (k < r->key) r->left = insert(r->left, k, m);
        else if (k > r->key) r->right = insert(r->right, k, m);
        else cout << "Keyword already exists!\n";
        return r;
    }

    Node* findMin(Node* r) {
        while (r && r->left) r = r->left;
        return r;
    }

    Node* remove(Node* r, string k) {
        if (!r) return nullptr;
        if (k < r->key) r->left = remove(r->left, k);
        else if (k > r->key) r->right = remove(r->right, k);
        else {
            if (!r->left) return r->right;
            if (!r->right) return r->left;
            Node* t = findMin(r->right);
            r->key = t->key; r->meaning = t->meaning;
            r->right = remove(r->right, t->key);
        }
        return r;
    }

    void inorder(Node* r) {
        if (r) {
            inorder(r->left);
            cout << r->key << " : " << r->meaning << endl;
            inorder(r->right);
        }
    }

    void reverseInorder(Node* r) {
        if (r) {
            reverseInorder(r->right);
            cout << r->key << " : " << r->meaning << endl;
            reverseInorder(r->left);
        }
    }

    bool search(Node* r, string k, int &cmp) {
        while (r) {
            cmp++;
            if (k == r->key) return true;
            r = (k < r->key) ? r->left : r->right;
        }
        return false;
    }

    int height(Node* r) {
        if (!r) return 0;
        return 1 + max(height(r->left), height(r->right));
    }

public:
    void add(string k, string m) { root = insert(root, k, m); }
    void del(string k) { root = remove(root, k); }
    void update(string k, string m) { del(k); add(k, m); }
    void showAsc() { inorder(root); }
    void showDesc() { reverseInorder(root); }
    void find(string k) {
        int cmp = 0;
        cout << (search(root, k, cmp) ? "Found" : "Not Found") << " in " << cmp << " comparisons\n";
    }
    void maxCmp() { cout << "Max comparisons: " << height(root) << endl; }
};

int main() {
    BST dict;
    int ch;
    string k, m;
    do {
        cout << "\n1.Add 2.Delete 3.Update 4.Asc 5.Desc 6.Search 7.MaxCmp 0.Exit\n> ";
        cin >> ch;
        switch (ch) {
            case 1: cout << "Keyword & meaning: "; cin >> k; cin.ignore(); getline(cin, m); dict.add(k, m); break;
            case 2: cout << "Delete keyword: "; cin >> k; dict.del(k); break;
            case 3: cout << "Update keyword: "; cin >> k; cin.ignore(); cout << "New meaning: "; getline(cin, m); dict.update(k, m); break;
            case 4: dict.showAsc(); break;
            case 5: dict.showDesc(); break;
            case 6: cout << "Search keyword: "; cin >> k; dict.find(k); break;
            case 7: dict.maxCmp(); break;
            case 0: cout << "Bye!\n"; break;
            default: cout << "Invalid!\n";
        }
    } while (ch != 0);
    return 0;
}
