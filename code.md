# Code: Tree Maps in C++

This page gives two examples. Start with `std::map`, the ordered map included with C++. Then read the small custom tree map to see how a binary search tree stores and searches pairs.

## Example 1: Use C++ `std::map`

`std::map` is declared in the `<map>` header. It stores unique keys and visits them in key order.

```cpp
#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<int, std::string> students;

    students[30] = "Sofia";
    students[20] = "Anna";
    students[40] = "Maya";
    students[10] = "David";
    students[25] = "Olena";

    // Assigning to an existing key changes its value.
    students[20] = "Maksym";

    // The entries are printed in ascending key order.
    for (const auto& [id, name] : students) {
        std::cout << id << " -> " << name << '\n';
    }

    // find() returns end() when the key is not present.
    auto result = students.find(25);
    if (result != students.end()) {
        std::cout << "Found key 25: " << result->second << '\n';
    }

    return 0;
}
```

The example uses C++17 structured bindings in the loop. The variable `id` receives each key; `name` receives its value.

Expected output:

```text
10 -> David
20 -> Maksym
25 -> Olena
30 -> Sofia
40 -> Maya
Found key 25: Olena
```

## Example 2: A small custom BST map

This version makes the tree links visible. It is an **unbalanced** binary search tree. It supports insert-or-update, search, and ordered printing. It is a learning example, not a replacement for `std::map`.

Save as `code.cpp`:

```cpp
#include <iostream>
#include <string>

struct Node {
    int key;
    std::string value;
    Node* left;
    Node* right;

    Node(int newKey, const std::string& newValue)
        : key(newKey), value(newValue), left(nullptr), right(nullptr) {}
};

class TreeMap {
private:
    Node* root = nullptr;

    Node* insertNode(Node* node, int key, const std::string& value) {
        if (node == nullptr) {
            return new Node(key, value);
        }

        if (key < node->key) {
            node->left = insertNode(node->left, key, value);
        } else if (key > node->key) {
            node->right = insertNode(node->right, key, value);
        } else {
            // The key exists, so update its value.
            node->value = value;
        }

        return node;
    }

    Node* findNode(Node* node, int key) const {
        if (node == nullptr || node->key == key) {
            return node;
        }

        if (key < node->key) {
            return findNode(node->left, key);
        }

        return findNode(node->right, key);
    }

    void printInOrder(Node* node) const {
        if (node == nullptr) {
            return;
        }

        printInOrder(node->left);
        std::cout << node->key << " -> " << node->value << '\n';
        printInOrder(node->right);
    }

    void destroy(Node* node) {
        if (node == nullptr) {
            return;
        }

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~TreeMap() {
        destroy(root);
    }

    void insert(int key, const std::string& value) {
        root = insertNode(root, key, value);
    }

    bool get(int key, std::string& value) const {
        Node* result = findNode(root, key);

        if (result == nullptr) {
            return false;
        }

        value = result->value;
        return true;
    }

    void print() const {
        printInOrder(root);
    }
};

int main() {
    TreeMap students;

    students.insert(30, "Sofia");
    students.insert(20, "Anna");
    students.insert(40, "Maya");
    students.insert(10, "David");
    students.insert(25, "Olena");
    students.insert(20, "Maksym"); // Updates the value for key 20.

    std::cout << "Students in key order:\n";
    students.print();

    std::string name;
    if (students.get(25, name)) {
        std::cout << "Found key 25: " << name << '\n';
    } else {
        std::cout << "Key 25 was not found.\n";
    }

    return 0;
}
```

## Build and run

Use a C++17 compiler such as `g++`. Save one of the examples as `main.cpp`, then run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o treemap
./treemap
```
