# Analysis: Time and Memory

Let `n` mean the number of key–value pairs. Let `h` mean the height of the custom BST, or the number of levels on its longest path.

## `std::map` costs

| Operation | Time | Extra space |
|---|---:|---:|
| Find a key | O(log n) | O(1) for the lookup itself |
| Insert or update a key | O(log n) | O(1) extra for the operation; O(n) total storage for all pairs |
| Remove a key | O(log n) | O(1) extra for the operation |
| Print every pair | O(n) | O(1) extra when using an iterator |

These are the complexity guarantees for the common `std::map` operations. The C++ standard does not require a specific internal tree design.

## Custom BST costs

| Operation | If the tree stays balanced | Worst case for this unbalanced example | Extra call-stack space |
|---|---:|---:|---:|
| Insert or update | O(log n) | O(n) | O(h) |
| Search | O(log n) | O(n) | O(h) |
| Print all pairs | O(n) | O(n) | O(h) |

The custom BST stores `n` nodes, so its total storage is O(n). If keys arrive in sorted order, the tree may become a chain. Then its height is O(n), and searching for a key near the end may compare against many nodes. A balanced tree has height around O(log n), so it needs fewer comparisons.

## Measured results

No timing or memory benchmark has been run for this teaching example. The values above are Big-O estimates, not measured results. Do not report made-up timings as if they were measured.

For a real comparison, run both implementations on the same computer with several data sizes, such as 1,000, 10,000, and 100,000 keys. Try random key order and sorted key order. Record the compiler, computer, elapsed time, and peak memory. Sorted input is especially important for the custom BST because it does not balance itself.

| Version and input order | Number of keys | Time | Peak memory | Computer/compiler |
|---|---:|---:|---:|---|
| Not measured | — | — | — | — |

## Main lesson

Use `std::map` when you want an ordered map with dependable logarithmic operation costs. Use the custom BST to learn how comparisons, nodes, and branches work.
