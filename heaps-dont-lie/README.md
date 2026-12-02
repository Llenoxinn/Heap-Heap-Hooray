# Heaps Don't Lie — DSA & LeetCode Heap Study Playbook

A comprehensive C++ study collection of **46 classic DSA & LeetCode Heap problems** (10 Easy, 20 Medium, 16 Hard) plus **8 Black-Box Heap ADT problems** inside [`adt/`](adt/README.md), designed to build **LeetCode pattern recognition**, trace intuition, optimal-vs-heap trade-off analysis, and clean from-scratch heap implementations.

Every problem inside `easy/`, `medium/`, and `hard/` lives in its own folder `<two-digit-num>-<kebab-case-title>/` and provides **three files**:
1. **Guide & Analysis (`<num>-<slug>.md`)**: Trigger recognition, brute force bottleneck, custom Heap vs. fastest optimal trade-offs, dry-run trace tables, edge cases, and complexity proofs.
2. **Standard C++ (`<num>-<slug>.cpp`)**: Implements custom 1-indexed `MinHeap`, `MaxHeap`, or `heapify` from scratch (no `std::priority_queue`, `std::make_heap`, `std::push_heap`, `std::pop_heap`, `std::set`, `std::map`, `std::unordered_map`, or `std::unordered_set`). New LeetCode problems implement **both** the Heap approach and the fastest optimal comparison variant.
3. **Pure Raw-Array C++ (`<num>-<slug>-array.cpp`)**: Zero STL containers (`vector`, `list`, `map`, `set`, `queue`, `stack`, `algorithm`, `string`) — uses fixed-size raw arrays (`#define MAX ...`, `items[MAX]`, `int size`, `int arr[]`, `int n`) directly matching [`Heap-Implementation-OPTIMIZED.cpp`](../Heap-Implementation-OPTIMIZED.cpp) and [`heapSort.cpp`](../heapSort.cpp).

All new `.cpp` / `.hpp` files:
- Use **no global variables**, **no `const`**, **no `static`**, and **no `Node*` parameters** in helper methods.
- Compile cleanly with `g++ -std=c++17 -Wall -Wextra -Werror` and run self-checking `main()` test suites.

### `-solved` Folder Convention (`Acetylsphae`)
- Any problem folder confirmed solved on the repository author's LeetCode profile (`https://leetcode.com/u/Acetylsphae/`) receives the URL-safe **`-solved`** suffix (e.g., `06-last-stone-weight-solved/`).
- Profile audit via LeetCode's public GraphQL API (`matchedUser` + `tagProblemCounts` + `recentAcSubmissionList`): **45 total solved (34 Easy, 10 Medium, 1 Hard)**, **0 Heap / Priority Queue problems solved to date**, so zero folders carry `-solved` currently.

---

## Black-Box Heap ADT Lab (`adt/`)

Explore **[`adt/`](adt/README.md)** to see strict interface-vs-implementation decoupling in practice:
- [`adt/heap_adt.hpp`](adt/heap_adt.hpp) defines two interchangeable heap backends exposing the **exact same public contract** (`push`, `pop`, `top`, `getSize`, `isEmpty`, `clear`):
  1. **`BinaryHeap<T, Cmp>`** — 1-indexed 2-ary heap (`parent = curr / 2`).
  2. **`DaryHeap<T, Cmp>`** — 0-indexed 4-ary heap (`parent = (curr - 1) / 4`).
- **8 curated LeetCode problems** inside [`adt/`](adt/README.md) are written once as black-box template consumers and verified against **both** backends in `main()`.

---

## LeetCode Pattern Recognition Cheat Sheet

When reading a problem prompt, look for these triggers:

| Pattern | Prompt Triggers | Which Heap? |
| :--- | :--- | :--- |
| **1. Top-K / K-th Element** | *"K-th largest"*, *"K-th smallest"*, *"Top K frequent"*, *"K closest"* | **Opposite heap of size $K$**: Min-Heap of size $K$ for K-th *largest*; Max-Heap of size $K$ for K-th *smallest*. |
| **2. K-Way Merge** | *"Merge K sorted lists/arrays"*, *"Smallest range across K lists"*, *"K-th smallest in sorted matrix"* | **Min-Heap** (or Max-Heap) holding 1 active frontier element per list/row/stream. |
| **3. Two Heaps & Lazy Deletion** | *"Median in a stream"*, *"Sliding window median"*, *"Split into min/max halves"* | **Max-Heap** (lower half) + **Min-Heap** (upper half), balanced within size $\pm 1$ + `LazyMap` tombstones for deletions. |
| **4. Greedy Combination & Regret** | *"Smash heaviest stones"*, *"Connect ropes"*, *"Huffman coding"*, *"Ladders vs. bricks"*, *"Fill cups"* | **Min-Heap** when combining/swapping smallest; **Max-Heap** when transforming largest available. |
| **5. Cooldown / Holdback Scheduling** | *"Task scheduler cooldown `n`"*, *"No adjacent equal characters"* | **Max-Heap** of remaining frequencies + FIFO cooldown queue or 1-step holdback variable. |
| **6. Dual-Heap Unlocking** | *"Max capital from `k` projects (`IPO`)"*, *"Unlock by threshold, pick max reward"* | **Min-Heap** (locked by minimum cost/time) + **Max-Heap** (unlocked pool sorted by reward). |
| **7. Graphs, Sweep-Line & Flood-Fill** | *"Dijkstra / Prim MST"*, *"Skyline active max"*, *"2D Trapping Rain Water"* | **Min-Heap** expanding lowest distance/boundary wall inward; **Max-Heap** (with lazy deletion) for active height. |
| **8. Structural & In-Place Heap** | *"Heap sort"*, *"Check if tree/array is heap"*, *"Convert Min-Heap to Max-Heap"*, *"BST to Min-Heap"* | Direct **0-indexed / 1-indexed** parent-child formulas and $O(n)$ bottom-up `heapify`. |

---

## Easy Problems (10)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Check if an array is Heap | [Guide](easy/01-check-if-array-is-heap/01-check-if-array-is-heap.md) | [Code](easy/01-check-if-array-is-heap/01-check-if-array-is-heap.cpp) | [Raw Array](easy/01-check-if-array-is-heap/01-check-if-array-is-heap-array.cpp) | Parent-child invariant check |
| 02 | K'th Smallest & K'th Largest | [Guide](easy/02-kth-smallest-and-kth-largest/02-kth-smallest-and-kth-largest.md) | [Code](easy/02-kth-smallest-and-kth-largest/02-kth-smallest-and-kth-largest.cpp) | [Raw Array](easy/02-kth-smallest-and-kth-largest/02-kth-smallest-and-kth-largest-array.cpp) | Opposite heap of size $K$ |
| 03 | Heap Sort (Ascending) | [Guide](easy/03-heap-sort/03-heap-sort.md) | [Code](easy/03-heap-sort/03-heap-sort.cpp) | [Raw Array](easy/03-heap-sort/03-heap-sort-array.cpp) | Build Max-Heap + extract to end |
| 04 | Heap Sort (Decreasing Order) | [Guide](easy/04-heap-sort-decreasing-order/04-heap-sort-decreasing-order.md) | [Code](easy/04-heap-sort-decreasing-order/04-heap-sort-decreasing-order.cpp) | [Raw Array](easy/04-heap-sort-decreasing-order/04-heap-sort-decreasing-order-array.cpp) | Build Min-Heap + extract to end |
| 05 | Height of a Heap with $N$ Nodes | [Guide](easy/05-height-of-heap-with-n-nodes/05-height-of-heap-with-n-nodes.md) | [Code](easy/05-height-of-heap-with-n-nodes/05-height-of-heap-with-n-nodes.cpp) | [Raw Array](easy/05-height-of-heap-with-n-nodes/05-height-of-heap-with-n-nodes-array.cpp) | Complete binary tree level math |
| 06 | Last Stone Weight (**LC #1046**) | [Guide](easy/06-last-stone-weight/06-last-stone-weight.md) | [Code](easy/06-last-stone-weight/06-last-stone-weight.cpp) | [Raw Array](easy/06-last-stone-weight/06-last-stone-weight-array.cpp) | Greedy Max-Heap vs. Bucket Sweep |
| 07 | Relative Ranks (**LC #506**) | [Guide](easy/07-relative-ranks/07-relative-ranks.md) | [Code](easy/07-relative-ranks/07-relative-ranks.cpp) | [Raw Array](easy/07-relative-ranks/07-relative-ranks-array.cpp) | Indexed Max-Heap vs. Direct Bucket |
| 08 | Take Gifts From the Richest Pile (**LC #2558**) | [Guide](easy/08-take-gifts-from-the-richest-pile/08-take-gifts-from-the-richest-pile.md) | [Code](easy/08-take-gifts-from-the-richest-pile/08-take-gifts-from-the-richest-pile.cpp) | [Raw Array](easy/08-take-gifts-from-the-richest-pile/08-take-gifts-from-the-richest-pile-array.cpp) | Floyd build + in-place `replaceMax` |
| 09 | The K Weakest Rows in a Matrix (**LC #1337**) | [Guide](easy/09-the-k-weakest-rows-in-a-matrix/09-the-k-weakest-rows-in-a-matrix.md) | [Code](easy/09-the-k-weakest-rows-in-a-matrix/09-the-k-weakest-rows-in-a-matrix.cpp) | [Raw Array](easy/09-the-k-weakest-rows-in-a-matrix/09-the-k-weakest-rows-in-a-matrix-array.cpp) | Binary search + MaxHeap vs. Vertical sweep |
| 10 | Minimum Amount of Time to Fill Cups (**LC #2335**) | [Guide](easy/10-minimum-amount-of-time-to-fill-cups/10-minimum-amount-of-time-to-fill-cups.md) | [Code](easy/10-minimum-amount-of-time-to-fill-cups/10-minimum-amount-of-time-to-fill-cups.cpp) | [Raw Array](easy/10-minimum-amount-of-time-to-fill-cups/10-minimum-amount-of-time-to-fill-cups-array.cpp) | Max-Heap pair reduction vs. $O(1)$ math |

---

## Medium Problems (20)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Nearly Sorted ($k$-Sorted) Array | [Guide](medium/01-nearly-sorted-array/01-nearly-sorted-array.md) | [Code](medium/01-nearly-sorted-array/01-nearly-sorted-array.cpp) | [Raw Array](medium/01-nearly-sorted-array/01-nearly-sorted-array-array.cpp) | Sliding window Min-Heap of size $k+1$ |
| 02 | K Largest & K Smallest Elements | [Guide](medium/02-k-largest-and-k-smallest-elements/02-k-largest-and-k-smallest-elements.md) | [Code](medium/02-k-largest-and-k-smallest-elements/02-k-largest-and-k-smallest-elements.cpp) | [Raw Array](medium/02-k-largest-and-k-smallest-elements/02-k-largest-and-k-smallest-elements-array.cpp) | Opposite heap of size $K$ |
| 03 | $k$ Closest Elements | [Guide](medium/03-k-closest-elements/03-k-closest-elements.md) | [Code](medium/03-k-closest-elements/03-k-closest-elements.cpp) | [Raw Array](medium/03-k-closest-elements/03-k-closest-elements-array.cpp) | Max-Heap of `(distance, value)` size $k$ |
| 04 | Max Diff Between Two $m$-Sized Subsets | [Guide](medium/04-max-diff-between-two-m-sized-subsets/04-max-diff-between-two-m-sized-subsets.md) | [Code](medium/04-max-diff-between-two-m-sized-subsets/04-max-diff-between-two-m-sized-subsets.cpp) | [Raw Array](medium/04-max-diff-between-two-m-sized-subsets/04-max-diff-between-two-m-sized-subsets-array.cpp) | Min-Heap + Max-Heap subset selection |
| 05 | Check if Binary Tree is Heap | [Guide](medium/05-check-if-binary-tree-is-heap/05-check-if-binary-tree-is-heap.md) | [Code](medium/05-check-if-binary-tree-is-heap/05-check-if-binary-tree-is-heap.cpp) | [Raw Array](medium/05-check-if-binary-tree-is-heap/05-check-if-binary-tree-is-heap-array.cpp) | Completeness + heap order check |
| 06 | Huffman Coding | [Guide](medium/06-huffman-coding/06-huffman-coding.md) | [Code](medium/06-huffman-coding/06-huffman-coding.cpp) | [Raw Array](medium/06-huffman-coding/06-huffman-coding-array.cpp) | Greedy Min-Heap tree merging |
| 07 | Nodes Less Than Value in Min-Heap | [Guide](medium/07-nodes-less-than-value-in-min-heap/07-nodes-less-than-value-in-min-heap.md) | [Code](medium/07-nodes-less-than-value-in-min-heap/07-nodes-less-than-value-in-min-heap.cpp) | [Raw Array](medium/07-nodes-less-than-value-in-min-heap/07-nodes-less-than-value-in-min-heap-array.cpp) | Pruned DFS on heap array |
| 08 | Connect $n$ Ropes with Minimum Cost | [Guide](medium/08-connect-n-ropes-minimum-cost/08-connect-n-ropes-minimum-cost.md) | [Code](medium/08-connect-n-ropes-minimum-cost/08-connect-n-ropes-minimum-cost.cpp) | [Raw Array](medium/08-connect-n-ropes-minimum-cost/08-connect-n-ropes-minimum-cost-array.cpp) | Greedy Min-Heap combine-two-smallest |
| 09 | $K$ Maximum Sum Combinations | [Guide](medium/09-k-maximum-sum-combinations/09-k-maximum-sum-combinations.md) | [Code](medium/09-k-maximum-sum-combinations/09-k-maximum-sum-combinations.cpp) | [Raw Array](medium/09-k-maximum-sum-combinations/09-k-maximum-sum-combinations-array.cpp) | Max-Heap + visited `(i, j)` frontier |
| 10 | K'th Largest in a Stream | [Guide](medium/10-kth-largest-in-a-stream/10-kth-largest-in-a-stream.md) | [Code](medium/10-kth-largest-in-a-stream/10-kth-largest-in-a-stream.cpp) | [Raw Array](medium/10-kth-largest-in-a-stream/10-kth-largest-in-a-stream-array.cpp) | Fixed-size $K$ Min-Heap |
| 11 | Largest Triplet Product in a Stream | [Guide](medium/11-largest-triplet-product-in-a-stream/11-largest-triplet-product-in-a-stream.md) | [Code](medium/11-largest-triplet-product-in-a-stream/11-largest-triplet-product-in-a-stream.cpp) | [Raw Array](medium/11-largest-triplet-product-in-a-stream/11-largest-triplet-product-in-a-stream-array.cpp) | Top-3 Min-Heap in a stream |
| 12 | $k$ Most Frequent Elements (**LC #347**) | [Guide](medium/12-k-most-frequent/12-k-most-frequent.md) | [Code](medium/12-k-most-frequent/12-k-most-frequent.cpp) | [Raw Array](medium/12-k-most-frequent/12-k-most-frequent-array.cpp) | Frequency count + Min-Heap of size $k$ |
| 13 | Convert Min-Heap to Max-Heap | [Guide](medium/13-min-heap-to-max-heap/13-min-heap-to-max-heap.md) | [Code](medium/13-min-heap-to-max-heap/13-min-heap-to-max-heap.cpp) | [Raw Array](medium/13-min-heap-to-max-heap/13-min-heap-to-max-heap-array.cpp) | $O(n)$ bottom-up `maxHeapify` |
| 14 | Check Min-Heap from Level Order | [Guide](medium/14-check-min-heap-from-level-order/14-check-min-heap-from-level-order.md) | [Code](medium/14-check-min-heap-from-level-order/14-check-min-heap-from-level-order.cpp) | [Raw Array](medium/14-check-min-heap-from-level-order/14-check-min-heap-from-level-order-array.cpp) | Level-order parent-child invariant |
| 15 | Convert BST to Min-Heap | [Guide](medium/15-bst-to-min-heap/15-bst-to-min-heap.md) | [Code](medium/15-bst-to-min-heap/15-bst-to-min-heap.cpp) | [Raw Array](medium/15-bst-to-min-heap/15-bst-to-min-heap-array.cpp) | Inorder sorted array + Preorder fill |
| 16 | $K$ Closest Points to the Origin (**LC #973**) | [Guide](medium/16-k-closest-points-to-origin/16-k-closest-points-to-origin.md) | [Code](medium/16-k-closest-points-to-origin/16-k-closest-points-to-origin.cpp) | [Raw Array](medium/16-k-closest-points-to-origin/16-k-closest-points-to-origin-array.cpp) | Max-Heap of size $K$ by $x^2 + y^2$ |
| 17 | Task Scheduler (**LC #621**) | [Guide](medium/17-task-scheduler/17-task-scheduler.md) | [Code](medium/17-task-scheduler/17-task-scheduler.cpp) | [Raw Array](medium/17-task-scheduler/17-task-scheduler-array.cpp) | Max-Heap + cooldown queue vs. $O(m)$ frame math |
| 18 | Reorganize String (**LC #767**) | [Guide](medium/18-reorganize-string/18-reorganize-string.md) | [Code](medium/18-reorganize-string/18-reorganize-string.cpp) | [Raw Array](medium/18-reorganize-string/18-reorganize-string-array.cpp) | Max-Heap + holdback vs. Even/Odd interleaving |
| 19 | Kth Smallest in a Sorted Matrix (**LC #378**) | [Guide](medium/19-kth-smallest-element-in-a-sorted-matrix/19-kth-smallest-element-in-a-sorted-matrix.md) | [Code](medium/19-kth-smallest-element-in-a-sorted-matrix/19-kth-smallest-element-in-a-sorted-matrix.cpp) | [Raw Array](medium/19-kth-smallest-element-in-a-sorted-matrix/19-kth-smallest-element-in-a-sorted-matrix-array.cpp) | 2D K-way Min-Heap vs. Value binary search |
| 20 | Furthest Building You Can Reach (**LC #1642**) | [Guide](medium/20-furthest-building-you-can-reach/20-furthest-building-you-can-reach.md) | [Code](medium/20-furthest-building-you-can-reach/20-furthest-building-you-can-reach.cpp) | [Raw Array](medium/20-furthest-building-you-can-reach/20-furthest-building-you-can-reach-array.cpp) | Bounded Min-Heap size $L$ vs. Max-Heap reclaim |

---

## Hard Problems (16)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | The Skyline Problem (**LC #218**) | [Guide](hard/01-the-skyline-problem/01-the-skyline-problem.md) | [Code](hard/01-the-skyline-problem/01-the-skyline-problem.cpp) | [Raw Array](hard/01-the-skyline-problem/01-the-skyline-problem-array.cpp) | Sweep-line + Max-Heap lazy deletion |
| 02 | Median in a Stream (**LC #295**) | [Guide](hard/02-median-in-a-stream/02-median-in-a-stream.md) | [Code](hard/02-median-in-a-stream/02-median-in-a-stream.cpp) | [Raw Array](hard/02-median-in-a-stream/02-median-in-a-stream-array.cpp) | Two Heaps (Max-Heap + Min-Heap) |
| 03 | K-th Largest Sum Subarray | [Guide](hard/03-kth-largest-sum-subarray/03-kth-largest-sum-subarray.md) | [Code](hard/03-kth-largest-sum-subarray/03-kth-largest-sum-subarray.cpp) | [Raw Array](hard/03-kth-largest-sum-subarray/03-kth-largest-sum-subarray-array.cpp) | Prefix sums + Min-Heap of size $K$ |
| 04 | Sort Elements by Frequency | [Guide](hard/04-sort-by-frequency/04-sort-by-frequency.md) | [Code](hard/04-sort-by-frequency/04-sort-by-frequency.cpp) | [Raw Array](hard/04-sort-by-frequency/04-sort-by-frequency-array.cpp) | Frequency count + Max-Heap tie-breaker |
| 05 | Merge $k$ Sorted Arrays & Linked Lists (**LC #23**) | [Guide](hard/05-merge-k-sorted-arrays-and-linked-lists/05-merge-k-sorted-arrays-and-linked-lists.md) | [Code](hard/05-merge-k-sorted-arrays-and-linked-lists/05-merge-k-sorted-arrays-and-linked-lists.cpp) | [Raw Array](hard/05-merge-k-sorted-arrays-and-linked-lists/05-merge-k-sorted-arrays-and-linked-lists-array.cpp) | K-way merge Min-Heap |
| 06 | Range Covering $K$ Sorted Lists (**LC #632**) | [Guide](hard/06-range-covering-k-sorted-lists/06-range-covering-k-sorted-lists.md) | [Code](hard/06-range-covering-k-sorted-lists/06-range-covering-k-sorted-lists.cpp) | [Raw Array](hard/06-range-covering-k-sorted-lists/06-range-covering-k-sorted-lists-array.cpp) | K-way Min-Heap + running max |
| 07 | Prim's Minimum Spanning Tree | [Guide](hard/07-prims-minimum-spanning-tree/07-prims-minimum-spanning-tree.md) | [Code](hard/07-prims-minimum-spanning-tree/07-prims-minimum-spanning-tree.cpp) | [Raw Array](hard/07-prims-minimum-spanning-tree/07-prims-minimum-spanning-tree-array.cpp) | Greedy MST with edge Min-Heap |
| 08 | Dijkstra's Shortest Path | [Guide](hard/08-dijkstras-shortest-path/08-dijkstras-shortest-path.md) | [Code](hard/08-dijkstras-shortest-path/08-dijkstras-shortest-path.cpp) | [Raw Array](hard/08-dijkstras-shortest-path/08-dijkstras-shortest-path-array.cpp) | Shortest-distance Min-Heap |
| 09 | Sort Numbers from Different Machines | [Guide](hard/09-sort-from-different-machines/09-sort-from-different-machines.md) | [Code](hard/09-sort-from-different-machines/09-sort-from-different-machines.cpp) | [Raw Array](hard/09-sort-from-different-machines/09-sort-from-different-machines-array.cpp) | K-way merge across machine lists |
| 10 | Largest Derangement of a Sequence | [Guide](hard/10-largest-derangement-of-sequence/10-largest-derangement-of-sequence.md) | [Code](hard/10-largest-derangement-of-sequence/10-largest-derangement-of-sequence.cpp) | [Raw Array](hard/10-largest-derangement-of-sequence/10-largest-derangement-of-sequence-array.cpp) | Greedy Max-Heap + last-two fix |
| 11 | Merge Two Binary Max Heaps | [Guide](hard/11-merge-two-binary-max-heaps/11-merge-two-binary-max-heaps.md) | [Code](hard/11-merge-two-binary-max-heaps/11-merge-two-binary-max-heaps.cpp) | [Raw Array](hard/11-merge-two-binary-max-heaps/11-merge-two-binary-max-heaps-array.cpp) | Concatenate + $O(N+M)$ `maxHeapify` |
| 12 | Sum Between $k_1$'th and $k_2$'th Smallest | [Guide](hard/12-sum-between-k1th-and-k2th-smallest/12-sum-between-k1th-and-k2th-smallest.md) | [Code](hard/12-sum-between-k1th-and-k2th-smallest/12-sum-between-k1th-and-k2th-smallest.cpp) | [Raw Array](hard/12-sum-between-k1th-and-k2th-smallest/12-sum-between-k1th-and-k2th-smallest-array.cpp) | Min-Heap / Max-Heap range extraction |
| 13 | Data Structure with $O(1)$ Min & Max | [Guide](hard/13-data-structure-with-min-and-max/13-data-structure-with-min-and-max.md) | [Code](hard/13-data-structure-with-min-and-max/13-data-structure-with-min-and-max.cpp) | [Raw Array](hard/13-data-structure-with-min-and-max/13-data-structure-with-min-and-max-array.cpp) | Synchronized Min-Heap + Max-Heap + DLL |
| 14 | IPO (**LC #502**) | [Guide](hard/14-ipo/14-ipo.md) | [Code](hard/14-ipo/14-ipo.cpp) | [Raw Array](hard/14-ipo/14-ipo-array.cpp) | Dual-heap vs. MergeSort + single Max-Heap |
| 15 | Sliding Window Median (**LC #480**) | [Guide](hard/15-sliding-window-median/15-sliding-window-median.md) | [Code](hard/15-sliding-window-median/15-sliding-window-median.cpp) | [Raw Array](hard/15-sliding-window-median/15-sliding-window-median-array.cpp) | Two Heaps + custom `LazyMap` vs. sorted window |
| 16 | Trapping Rain Water II (**LC #407**) | [Guide](hard/16-trapping-rain-water-ii/16-trapping-rain-water-ii.md) | [Code](hard/16-trapping-rain-water-ii/16-trapping-rain-water-ii.cpp) | [Raw Array](hard/16-trapping-rain-water-ii/16-trapping-rain-water-ii-array.cpp) | Boundary Min-Heap flood-fill vs. grid relaxation |

---

## Compiling & Running Any Problem

```powershell
# Standard C++ (custom Heap + optimal comparison)
g++ -std=c++17 -Wall -Wextra -Werror heaps-dont-lie/easy/06-last-stone-weight/06-last-stone-weight.cpp -o temp_run.exe
.\temp_run.exe
Remove-Item temp_run.exe

# Pure Raw-Array C++ (zero STL containers)
g++ -std=c++17 -Wall -Wextra -Werror heaps-dont-lie/easy/06-last-stone-weight/06-last-stone-weight-array.cpp -o temp_run.exe
.\temp_run.exe
Remove-Item temp_run.exe

# Black-Box HeapADT Lab (runs both BinaryHeap and DaryHeap)
g++ -std=c++17 -Wall -Wextra -Werror heaps-dont-lie/adt/01-last-stone-weight/01-last-stone-weight.cpp -o temp_run.exe
.\temp_run.exe
Remove-Item temp_run.exe
```

---

## Companion Resources

- **Repository Root:** [`Heap-Heap-Hooray`](../README.md) · [`heapNotes.md`](../heapNotes.md)
- **Black-Box ADT Lab:** [`heaps-dont-lie/adt/`](adt/README.md) · [`heap_adt.hpp`](adt/heap_adt.hpp)
- **Coursework Hub:** [`Data-Structures-Machine-Problems`](https://github.com/Llenoxinn/Data-Structures-Machine-Problems) (pairs with [`MP 13: Min-Heap Array Validator`](https://github.com/Llenoxinn/Data-Structures-Machine-Problems/tree/main/MP%2013))
- **Next Playbook:** [`HashbyHash / hashuh`](https://github.com/Llenoxinn/HashbyHash/tree/main/hashuh) — Hashing & Hash Table DSA/LeetCode Playbook
