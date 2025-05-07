#include<iostream>
#include<string>
using namespace std;

class Node{
    public:
    string keyword, meaning;
    Node *left, *right;
};

class Dict{
    public:
    Node *root;
    Dict(){
        root=nullptr;
    }
    void insert(string keyword, string meaning){
        Node *temp= new Node;
        cout<<"ENter keyword: ";
        cin>>temp->keyword;
        cout<<"ENter meaning: ";
        cin>>temp->meaning;
        temp->right=temp->left=nullptr;
        if(root==nullptr){
            root=temp;
        }
        else{
            Node *p=root;
            Node *q=nullptr;
            while(p){
                q=p;
                if(p->keyword>temp->keyword){
                    p=p->left;
                }
                else{
                    p=p->right;
                }
            }
            if(q->keyword>temp->keyword){
                q->left=temp;
            }
            else{
                q->right=temp;
            }
        }
    }
    void display(Node *p){
        if(p==nullptr){
            return;
        }
        else{
            display(p->left);
            cout<<"Keyword: "<<p->keyword<<" Meaning: "<<p->meaning;
            display(p->right);
        }
    }
    
    bool search(string keyword){
        Node *p=root;
            while(p){
                if(p->keyword==keyword){
                    cout<<"Found: "<<p->meaning;
                    return true;
                }
                else if(p->keyword>keyword){
                    p=p->left;
                }
                else{
                    p=p->right;
                }
            }
            return false;
    }
    bool update(string keyword){
        Node *p=root;
        while(p!=nullptr){
            if(p->keyword==keyword){
                cout<<"ENter new meaning: ";
                cin>>p->keyword;
                return true;
            }
            else if(p->keyword>keyword){
                p=p->left;
            }
            else{
                p=p->right;
            }
        }
        return false;
    }
    
    Node *findmin(Node *p){
        if(p==nullptr){
            return p;
        }
        else{
            while(p->left!=nullptr){
                p=p->left;
            }
        }
        return p;
    }
    
    Node* Delete(Node *p,string keyword){
        if(p==nullptr){
            return p;
        }
        if(p->keyword>keyword){
            p->left=Delete(p->left,keyword);    
        }
        else if(p->keyword<keyword){
            p->right=Delete(p->right,keyword);
        }
        else{
            if(p->left==nullptr && p->right==nullptr){
                delete p;
                return nullptr;
            }
            else if(p->left==nullptr){
                Node *temp=p;
                p=p->right;
                delete temp;
                return p;
            }
            else if(p->right==nullptr){
                Node*temp=p;
                p=p->left;
                delete temp;
                return p;
            }
            else{
                Node *temp= findmin(p->right);
                p->keyword=temp->keyword;
                p->meaning=temp->meaning;
                p->right=Delete(p->right,temp->keyword);
            }
        }
        return p;
    }
};
int main() {
    Dict dict;
    int choice, n;
    string keyword, meaning;

    do {
        cout << "\nMenu:\n";
        cout << "1. Insert\n2. Display\n3. Search\n4. Update\n5. Delete\n6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter number of entries to insert: ";
            cin >> n;
            for (int i = 0; i < n; ++i) {
                dict.insert(keyword, meaning);
            }
            break;
        case 2:
            if (dict.root == nullptr)
                cout << "Dictionary is empty!";
            else
                dict.display(dict.root);
            break;
        case 3:
            cout << "Enter keyword to search: ";
            cin >> keyword;
            if (!dict.search(keyword))
                cout << "\nKeyword not found!";
            break;
        case 4:
            cout << "Enter keyword to update: ";
            cin >> keyword;
            if (!dict.update(keyword))
                cout << "\nKeyword not found!";
            else
                cout << "Meaning updated!";
            break;
        case 5:
            cout << "Enter keyword to delete: ";
            cin >> keyword;
            dict.root = dict.Delete(dict.root, keyword);
            break;
        case 6:
            cout << "Exiting...";
            break;
        default:
            cout << "Invalid choice!";
        }

    } while (choice != 6);

    return 0;
}