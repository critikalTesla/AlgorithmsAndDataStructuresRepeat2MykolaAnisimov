#include <iostream>
#include <string>
using namespace std;

struct Node {
    int key;          // For example, a student ID
    string value;     // For example, a student name
    Node* left;
    Node* right;

    Node(int k, string v)
        : key(k), value(v), left(nullptr), right(nullptr) {
    }
};

class TreeMap {
private:
    Node* root = nullptr;

    Node* insert(Node* node, int key, const string& value) {
        if (node == nullptr) {
            return new Node(key, value);
        }

        if (key < node->key) {
            node->left = insert(node->left, key, value);
        }
        else if (key > node->key) {
            node->right = insert(node->right, key, value);
        }
        else {
            node->value = value; // Update the value for this key
        }

        return node;
    }

    Node* find(Node* node, int key) const {
        if (node == nullptr || node->key == key) {
            return node;
        }

        if (key < node->key) {
            return find(node->left, key);
        }

        return find(node->right, key);
    }

    void printInOrder(Node* node) const {
        if (node == nullptr) return;

        printInOrder(node->left);
        cout << node->key << " -> " << node->value << '\n';
        printInOrder(node->right);
    }

    void deleteTree(Node* node) {
        if (node == nullptr) return;

        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    ~TreeMap() {
        deleteTree(root);
    }

    void insert(int key, const string& value) {
        root = insert(root, key, value);
    } 

    void print() const {
        printInOrder(root);
    }

    void search(int key) const {
        Node* result = find(root, key);

        if (result != nullptr) {
            cout << "Found: " << result->key << " -> "
                << result->value << '\n';
        }
        else {
            cout << "Key " << key << " was not found.\n";
        }
    }
};

int main() {
    TreeMap students;

    students.insert(30, "Anna");
    students.insert(20, "Mark");
    students.insert(40, "Sofia");
    students.insert(10, "David");
    students.insert(25, "Olena");

    // The key 20 already exists, so this updates its value.
    students.insert(20, "Maksym");

    cout << "Tree map entries, ordered by key:\n";
    students.print();

    cout << "\nSearch for key 25:\n";
    students.search(25);

    cout << "\nSearch for key 99:\n";
    students.search(99);

    return 0;
}