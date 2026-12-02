# Black-Box Heap ADT Lab (`heaps-dont-lie/adt/`)

A dedicated study lab demonstrating **strict Abstract Data Type (ADT) decoupling** across **8 curated LeetCode Heap problems** (3 Easy, 3 Medium, 2 Hard).

Every solution in this subfolder:
- Includes [`heap_adt.hpp`](heap_adt.hpp) and writes the algorithm once as a generic `template <typename ...>` consumer.
- Calls **ONLY** the public ADT operations (`push`, `pop`, `top`, `getSize`, `isEmpty`, `clear`) — zero access to internal arrays, indices, or arity.
- Executes every test case in `main()` against **both** interchangeable heap implementations (`BinaryHeap` and `DaryHeap`) and verifies identical outputs.
- Follows all repository rules: zero STL priority-queue/map/set shortcuts, zero globals, zero `const`, zero `static`, and zero `Node*` parameters.

---

## Public HeapADT Contract Table

All backends in [`heap_adt.hpp`](heap_adt.hpp) expose the exact same public API parameterized by element type `T` and comparator `Cmp` (`MinCompare<T>`, `MaxCompare<T>`, or any user struct providing `bool isHigherPriority(T a, T b)`):

| Public Method | Return Type | Semantics | `BinaryHeap` ($d=2$) | `DaryHeap` ($d=4$) |
| :--- | :---: | :--- | :---: | :---: |
| `push(T val)` | `void` | Insert element and restore heap order via `siftUp` | $O(\log_2 n)$ | $O(\log_4 n)$ |
| `pop()` | `T` | Remove & return highest-priority element via `siftDown` (`T()` if empty) | $O(\log_2 n)$ | $O(4 \log_4 n)$ |
| `top()` | `T` | Peek highest-priority element without removing (`T()` if empty) | $O(1)$ | $O(1)$ |
| `getSize()` | `int` | Current number of stored elements | $O(1)$ | $O(1)$ |
| `isEmpty()` | `bool` | Returns `true` when `getSize() == 0` | $O(1)$ | $O(1)$ |
| `clear()` | `void` | Reset heap to empty state | $O(n)$ | $O(n)$ |

---

## Interchangeable Backends: `BinaryHeap` vs. `DaryHeap`

| Property | `BinaryHeap<T, Cmp>` | `DaryHeap<T, Cmp>` |
| :--- | :--- | :--- |
| **Branching Factor** | $d = 2$ (binary tree) | $d = 4$ (4-ary tree) |
| **Array Indexing** | **1-indexed** (`items[0]` sentinel) | **0-indexed** (no sentinel slot) |
| **Parent Index Formula** | `curr / 2` | `(curr - 1) / 4` |
| **Children Index Range** | `curr * 2`, `curr * 2 + 1` | `curr * 4 + 1` .. `curr * 4 + 4` |
| **Tree Height** | $\lfloor \log_2 n \rfloor$ | $\lfloor \log_4 n \rfloor = \frac{1}{2}\lfloor \log_2 n \rfloor$ |
| **Push vs. Pop Trade-Off** | Balanced (`~1 log2 n` push, `~2 log2 n` pop comps) | **2x faster pushes** (`~0.5 log2 n`) + better CPU cache locality across 4 contiguous children on `pop` |
| **Convenience Aliases** | `BinaryMinHeap<T>`, `BinaryMaxHeap<T>` | `DaryMinHeap<T>`, `DaryMaxHeap<T>` |

---

## Problem Index (8 Problems)

| # | LC # | Problem | Difficulty | Pattern | Guide | ADT C++ |
| :---: | :---: | :--- | :---: | :--- | :--- | :--- |
| 01 | #1046 | Last Stone Weight | Easy | Greedy `MaxHeap` simulation | [Guide](01-last-stone-weight/01-last-stone-weight.md) | [Code](01-last-stone-weight/01-last-stone-weight.cpp) |
| 02 | #703 | Kth Largest Element in a Stream | Easy | Fixed-size $K$ `MinHeap` stream | [Guide](02-kth-largest-element-in-a-stream/02-kth-largest-element-in-a-stream.md) | [Code](02-kth-largest-element-in-a-stream/02-kth-largest-element-in-a-stream.cpp) |
| 03 | #2558 | Take Gifts From the Richest Pile | Easy | Greedy `MaxHeap` modify-reinsert | [Guide](03-take-gifts-from-the-richest-pile/03-take-gifts-from-the-richest-pile.md) | [Code](03-take-gifts-from-the-richest-pile/03-take-gifts-from-the-richest-pile.cpp) |
| 04 | #215 | Kth Largest Element in an Array | Medium | Opposite-heap bounded size $K$ | [Guide](04-kth-largest-element-in-an-array/04-kth-largest-element-in-an-array.md) | [Code](04-kth-largest-element-in-an-array/04-kth-largest-element-in-an-array.cpp) |
| 05 | #973 | K Closest Points to Origin | Medium | Custom comparator `MaxHeap` size $K$ | [Guide](05-k-closest-points-to-origin/05-k-closest-points-to-origin.md) | [Code](05-k-closest-points-to-origin/05-k-closest-points-to-origin.cpp) |
| 06 | #767 | Reorganize String | Medium | Custom comparator `MaxHeap` + holdback | [Guide](06-reorganize-string/06-reorganize-string.md) | [Code](06-reorganize-string/06-reorganize-string.cpp) |
| 07 | #23 | Merge k Sorted Lists | Hard | Index-based K-way merge `MinHeap` | [Guide](07-merge-k-sorted-lists/07-merge-k-sorted-lists.md) | [Code](07-merge-k-sorted-lists/07-merge-k-sorted-lists.cpp) |
| 08 | #295 | Find Median from Data Stream | Hard | Dual `MaxHeap` + `MinHeap` stream | [Guide](08-find-median-from-data-stream/08-find-median-from-data-stream.md) | [Code](08-find-median-from-data-stream/08-find-median-from-data-stream.cpp) |

---

## Build & Run Any ADT Solution

```powershell
g++ -std=c++17 -Wall -Wextra -Werror heaps-dont-lie/adt/01-last-stone-weight/01-last-stone-weight.cpp -o temp_run.exe
.\temp_run.exe
Remove-Item temp_run.exe
```

Return to the main playbook index: [`heaps-dont-lie/README.md`](../README.md).
