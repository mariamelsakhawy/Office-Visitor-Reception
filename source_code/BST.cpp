#include <iostream>
#include <sstream>
#include <string>
using namespace std;

struct bstNode {
    int data;
    string name;
    bstNode* left;
    bstNode* right;

    bstNode(int id, string n) : data(id), name(n), left(NULL), right(NULL) {}
};

int readNumber() {
    string line;
    int num;
    while (true) {
        if (!getline(cin, line))
            return 0;
        stringstream ss(line);
        if (ss >> num) {
            ss >> ws;
            if (ss.eof())
                return num;
        }
        cout << "Please enter a valid number: ";
    }
}

string readName() {
    string name;
    while (true) {
        getline(cin, name);
        if (!name.empty())
            return name;
        cout << "Name cannot be empty. Enter name: ";
    }
}

bstNode* insert(bstNode* root, int id, const string& name, bool& added) {
    if (root == NULL) {
        added = true;
        return new bstNode(id, name);
    }
    if (id < root->data)
        root->left = insert(root->left, id, name, added);
    else if (id > root->data)
        root->right = insert(root->right, id, name, added);
    else
        added = false;
    return root;
}

bstNode* search(bstNode* root, int id) {
    if (root == NULL || root->data == id)
        return root;
    if (id > root->data)
        return search(root->right, id);
    return search(root->left, id);
}

bstNode* findMin(bstNode* bstnode) {
    while (bstnode->left != NULL)
        bstnode = bstnode->left;
    return bstnode;
}

bstNode* deleteNode(bstNode* root, int id, bool& deleted) {
    if (root == NULL) {
        deleted = false;
        return NULL;
    }
    if (id < root->data) {
        root->left = deleteNode(root->left, id, deleted);
    }
    else if (id > root->data) {
        root->right = deleteNode(root->right, id, deleted);
    }
    else {
        deleted = true;
        if (root->left == NULL) {
            bstNode* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            bstNode* temp = root->left;
            delete root;
            return temp;
        }
        bstNode* successor = findMin(root->right);
        root->data = successor->data;
        root->name = successor->name;
        bool dummy;
        root->right = deleteNode(root->right, successor->data, dummy);
    }
    return root;
}

void inorder(bstNode* node) {
    if (node == NULL)
        return;
    inorder(node->left);
    cout << node->data << " (" << node->name << ")  ";
    inorder(node->right);
}

void preorder(bstNode* bstnode) {
    if (bstnode == NULL)
        return;
    cout << bstnode->data << " (" << bstnode->name << ")  ";
    preorder(bstnode->left);
    preorder(bstnode->right);
}

void destroyTree(bstNode* node) {
    if (node == NULL)
        return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

int main() {
    bstNode* root = NULL;
    int choice;

    do {
        cout << "\n--- Visitor BST Menu ---\n"
            << "1. Add visitor\n"
            << "2. Search visitor by ID\n"
            << "3. Delete visitor\n"
            << "4. Show all visitors (Inorder)\n"
            << "5. Show tree (Preorder)\n"
            << "0. Exit\n"
            << "Choice: ";
        choice = readNumber();

        switch (choice) {
        case 1: {
            cout << "Enter visitor ID: ";
            int id = readNumber();
            if (id <= 0) {
                cout << "ID must be positive.\n";
                break;
            }
            cout << "Enter visitor name: ";
            string name = readName();
            bool added;
            root = insert(root, id, name, added);
            if (added)
                cout << "Visitor added successfully.\n";
            else
                cout << "This ID already exists!\n";
            break;
        }
        case 2: {
            if (root == NULL) {
                cout << "The tree is empty.\n";
                break;
            }
            cout << "Enter visitor ID to search: ";
            int id = readNumber();
            bstNode* result = search(root, id);
            if (result != NULL)
                cout << "Found: " << result->name << "\n";
            else
                cout << "Not found\n";
            break;
        }
        case 3: {
            if (root == NULL) {
                cout << "The tree is empty.\n";
                break;
            }
            cout << "Enter visitor ID to delete: ";
            int id = readNumber();
            bool deleted;
            root = deleteNode(root, id, deleted);
            if (deleted)
                cout << "Visitor deleted.\n";
            else
                cout << "Visitor not found.\n";
            break;
        }
        case 4:
            if (root == NULL) {
                cout << "The tree is empty.\n";
            }
            else {
                cout << "Inorder Traversal: ";
                inorder(root);
                cout << "\n";
            }
            break;
        case 5:
            if (root == NULL) {
                cout << "The tree is empty.\n";
            }
            else {
                cout << "Preorder Traversal: ";
                preorder(root);
                cout << "\n";
            }
            break;
        case 0:
            cout << "Goodbye.\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 0);

    destroyTree(root);
    return 0;
}

