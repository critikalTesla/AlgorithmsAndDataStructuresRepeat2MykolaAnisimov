# Design: How a Tree Map Works

## Binary search tree rule

The teaching implementation uses a **binary search tree (BST)**. Each node can have up to two children. For each node:

- keys smaller than the node's key belong in its left subtree;
- keys larger than the node's key belong in its right subtree;
- a key that is already present updates that node's value.

For example, insert the pairs `(30, Sofia)`, `(20, Anna)`, `(40, Maya)`, `(10, David)`, and `(25, Olena)`:

```text
                   [30: Sofia] - Root
                  /           \
          [20: Anna]          [40: Maya] - Branches
           /      \
 [10: David]    [25: Olena] - More Branches
```

The number before the colon is the key. The text after it is the value.

## Finding a key

To find key `25`:

1. Start at key `30`.
2. `25` is smaller than `30`, so go left to `20`.
3. `25` is larger than `20`, so go right.
4. The key `25` is found.

If the program reaches an empty child pointer, the key is not in the tree.

## Adding or updating a pair

Start at the root and compare the new key with the current key. Go left for a smaller key and right for a larger key. If the key already exists, replace its value. If the correct child position is empty, create a new node there.

## Printing pairs in order

An **inorder traversal** visits the left subtree, then the current node, then the right subtree. For a BST, this prints keys from smallest to largest:

```text
10, 20, 25, 30, 40
```

## Balanced and unbalanced trees

A tree is balanced when its branches stay roughly similar in height. A balanced tree needs only a small number of comparisons to reach a key. The custom BST in [code.md](code.md) does not balance itself. If keys arrive already sorted, it can turn into a long chain:

```text
10
  \
   20
     \
      30
        \
         40
```

The chain is still a valid BST, but searching it may take many comparisons. `std::map` gives logarithmic operation guarantees; its exact internal design is chosen by the C++ library implementation.

## Main parts of a node

```text
Node
├── key       identifier used for comparisons
├── value     information stored for the key
├── left      link to smaller keys
└── right     link to larger keys
```
