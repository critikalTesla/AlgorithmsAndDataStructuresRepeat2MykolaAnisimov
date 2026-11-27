# Tree Map in C++

This project explains a **Tree Map**: a collection of key–value pairs kept in key order using a search tree. The example design uses a binary search tree (BST) to show how insertion, lookup, and ordered traversal work.

> **Coursework presentation reminder:** slides alone are not sufficient. Include a spoken narration that explains the problem, how the tree works, the code, and the performance analysis while demonstrating the program.

## Table of contents

1. [Overview](overview.md) — problem framing, use cases, and why this structure was selected
2. [Design](design.md) — data structure, algorithms, and diagrams
3. [Code](code.md) — C++ example, build/run instructions, and sample input/output
4. [Analysis](analysis.md) — Big-O costs and measured-results status
5. [References](references.md) — sources and attributions

## Project summary

The example associates an integer key, such as a student ID, with a string value, such as a student name. It inserts pairs, updates an existing key, searches for a key, and prints all pairs in ascending key order.

The implementation described in these documents is an **unbalanced BST** for learning. Its performance can degrade to linear time if insertions make it highly skewed. C++'s standard `std::map` is a balanced ordered map and is generally the better choice in production code.
