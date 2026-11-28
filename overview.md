# Overview: Tree Maps and Tree Types in C++

## What is a map?

A **map** stores **key–value pairs**. The key identifies an item, and the value is the information connected to it.

| Key | Value |
|---:|---|
| 101 | Anna |
| 205 | David |
| 310 | Sofia |

Here, a student ID is the key and a student's name is the value. To find Anna, the program searches for key `101`.

A **tree map** is a map that uses a tree to organise its key–value pairs. A tree lets the program compare a key and choose which branch to follow. In C++, the standard ordered map is called `std::map`; there is no standard container named `TreeMap`.

## `std::map`, `std::multimap`, and `std::unordered_map`

The C++ containers below all store keys and values, but they differ in ordering and duplicate keys:

| C++ container | Keeps keys in order? | Allows repeated equivalent keys? | Usual reason to choose it |
|---|---|---|---|
| `std::map` | Yes | No | Need one value per key and sorted key order |
| `std::multimap` | Yes | Yes | Need sorted keys and several values for one key |
| `std::unordered_map` | No | No | Need one value per key; key order is not needed |
| `std::unordered_multimap` | No | Yes | Need repeated keys; key order is not needed |

The first two are ordered associative containers and provide logarithmic search, insertion, and removal. The unordered containers use hashing; their operations are usually fast on average, but can take linear time in the worst case. Choose by what your program needs: sorted order, duplicate keys, or neither.

## What kinds of trees can be used for map-like storage?

“Tree map” describes the job the container does; it does not name one particular tree shape. A key–value map can be built on different tree designs. These are common examples:

| Tree structure | How it arranges keys | When it can suit a map | Main difference or limit |
|---|---|---|---|
| **Plain binary search tree (BST)** | Smaller keys go left; larger keys go right | Teaching how comparisons, search, and sorted traversal work | Simple to understand, but may become a long chain. Search, insertion, and removal can then take O(n) time. |
| **AVL tree** | A BST that keeps the left and right subtree heights very close | When fast lookup in sorted order is important | It must rebalance after changes. Rotations help keep operations O(log n). |
| **Red–black tree** | A BST that uses node colours and balancing rules | Ordered maps with frequent lookups and updates | It keeps height under control with colour changes and rotations. Many C++ libraries use this design for `std::map`, but the C++ standard does not require it. |
| **B-tree or B+ tree** | A node can hold several keys and have many children | Large indexes, databases, and storage systems | Fewer tree levels can mean fewer slow storage reads. These are not the tree design required by standard `std::map`. |
| **Trie (prefix tree)** | Each step follows part of a key, often one character | Words, dictionaries, and prefix searches | It searches by key characters rather than comparing whole keys. It can use more memory, and it is not a general replacement for ordered `std::map`. |

These are different implementation choices for map-like tasks, not five built-in C++ `TreeMap` types. The standard library gives you `std::map` without asking you to build its internal tree yourself.

### Trees that are not a good fit for a general ordered map

- A **plain binary tree** without a key-ordering rule cannot choose a branch from a key comparison. It may need to scan every node to find a key.
- A **heap** keeps the smallest or largest priority near the top. It does not keep all keys in sorted search order, so finding an arbitrary key can require checking many nodes. Use a heap for priority queues, not as a general ordered map.

## How the custom BST example differs from `std::map`

The [code guide](code.md) includes a small custom BST so you can see each node and branch. It sends smaller keys left and larger keys right, but it does **not** rebalance. It is for learning.

`std::map` is the normal C++ choice when you need a sorted key–value container. It guarantees logarithmic time for searching, insertion, and removal. Its exact internal tree is selected by the standard-library implementation. For example, GCC's libstdc++ implements its ordered map tree using a red–black tree.

## Examples of use

- student ID to student name;
- product code to product details;
- word to definition;
- room number to room information;
- word prefix to matching dictionary entries, where a trie may be useful.

## Key terms

- **Key:** the identifier used to find an item.
- **Value:** the information stored for a key.
- **Node:** one tree item containing a key, a value, and links to child nodes.
- **Root:** the first or top node in a tree.
- **Traversal:** a way to visit the nodes in a chosen order.
- **Balanced tree:** a tree whose branches stay short enough to support efficient operations.
