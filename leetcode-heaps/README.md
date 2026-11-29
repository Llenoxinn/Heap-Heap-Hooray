# LeetCode Heaps — DSA & LeetCode Heap Study Playbook

A C++ study collection of **11 classic LeetCode Heap & Priority Queue problems** (Easy, Medium, and Hard), modeled after [`HashbyHash / hashuh`](https://github.com/Llenoxinn/HashbyHash/tree/main/hashuh) to build **LeetCode pattern recognition**, **Min-Heap vs. Max-Heap** intuition, and clean from-scratch C++ implementations.

Every problem provides **two standalone C++ solutions**:
1. **Standard C++ (`<slug>.cpp`)**: Implements its own custom `MinHeap` or `MaxHeap` from scratch (no `std::priority_queue`) using `std::vector` / `std::string` where helpful.
2. **Pure Raw-Array C++ (`<slug>-array.cpp`)**: Zero STL containers (`vector`, `list`, `map`, `set`, `queue`, `algorithm`, `string`) — uses fixed-size raw arrays (`#define MAX ...`, 1-indexed `items[MAX]`, `int size`, `int arr[], int n`) directly matching [`Heap-Implementation-OPTIMIZED.cpp`](../Heap-Implementation-OPTIMIZED.cpp).

All `.cpp` solutions:
- Use **no global variables**, **no `const`**, **no `static`**, and **no `Node*` parameters** in helper methods.
- Compile cleanly with `g++ -std=c++17 -Wall -Wextra` and include runnable `main()` test cases.

---

## LeetCode Pattern Recognition Cheat Sheet

When reading a problem prompt, look for these triggers:

| Pattern | Prompt Triggers | Heap Strategy |
| :--- | :--- | :--- |
| **1. Streaming Top-K** | *"K-th largest in a stream"*, *"Add elements dynamically"* | **Min-Heap of fixed size $k$**; root is always the $k$-th largest in $O(1)$. |
| **2. Greedy Simulation** | *"Smash two heaviest"*, *"Repeatedly reduce the largest pile"* | **Max-Heap**; extract the max (or top 2), transform, and re-insert in $O(\log n)$. |
| **3. Indexed Ranking** | *"Assign medals/ranks by score"*, *"Preserve original positions"* | **Max-Heap** storing `(score, originalIndex)` pairs; pop in descending order. |
| **4. Opposite-Heap Top-K** | *"K-th largest"*, *"Top K frequent"*, *"K closest points"* | **Opposite heap of size $k$**: Min-Heap of size $k$ for largest/most-frequent; Max-Heap of size $k$ for smallest/closest. |
| **5. Greedy Cooldown Scheduling** | *"Task scheduler with cooldown $n$"*, *"Reorganize with spacing"* | **Max-Heap** of remaining frequencies + **cooldown queue** holding `(remainingCount, readyTime)`. |
| **6. Two Heaps (Running Median)** | *"Median from data stream"*, *"Balance lower and upper halves"* | **Max-Heap** (lower half) + **Min-Heap** (upper half), kept within size $\pm 1$. |
| **7. K-Way Merge & Dual-Heap Greedy** | *"Merge K sorted lists"*, *"Maximize capital with $k$ projects"* | **Min-Heap** over active list frontiers, or **Min-Heap** (unlock by capital) + **Max-Heap** (pick max profit). |

---

## Easy Problems (4)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Kth Largest Element in a Stream (LC #703) | [Guide](easy/01-kth-largest-element-in-a-stream.md) | [Code](easy/01-kth-largest-element-in-a-stream.cpp) | [Raw Array](easy/01-kth-largest-element-in-a-stream-array.cpp) | Fixed-size $k$ Min-Heap |
| 02 | Last Stone Weight (LC #1046) | [Guide](easy/02-last-stone-weight.md) | [Code](easy/02-last-stone-weight.cpp) | [Raw Array](easy/02-last-stone-weight-array.cpp) | Greedy Max-Heap simulation |
| 03 | Relative Ranks (LC #506) | [Guide](easy/03-relative-ranks.md) | [Code](easy/03-relative-ranks.cpp) | [Raw Array](easy/03-relative-ranks-array.cpp) | Max-Heap of `(score, index)` |
| 04 | Take Gifts From the Richest Pile (LC #2558) | [Guide](easy/04-take-gifts-from-the-richest-pile.md) | [Code](easy/04-take-gifts-from-the-richest-pile.cpp) | [Raw Array](easy/04-take-gifts-from-the-richest-pile-array.cpp) | Max-Heap extract-modify-reinsert |

---

## Medium Problems (4)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Kth Largest Element in an Array (LC #215) | [Guide](medium/01-kth-largest-element-in-an-array.md) | [Code](medium/01-kth-largest-element-in-an-array.cpp) | [Raw Array](medium/01-kth-largest-element-in-an-array-array.cpp) | Opposite heap (Min-Heap size $k$) |
| 02 | Top K Frequent Elements (LC #347) | [Guide](medium/02-top-k-frequent-elements.md) | [Code](medium/02-top-k-frequent-elements.cpp) | [Raw Array](medium/02-top-k-frequent-elements-array.cpp) | Frequency count + Min-Heap size $k$ |
| 03 | K Closest Points to Origin (LC #973) | [Guide](medium/03-k-closest-points-to-origin.md) | [Code](medium/03-k-closest-points-to-origin.cpp) | [Raw Array](medium/03-k-closest-points-to-origin-array.cpp) | Max-Heap size $k$ by $x^2 + y^2$ |
| 04 | Task Scheduler (LC #621) | [Guide](medium/04-task-scheduler.md) | [Code](medium/04-task-scheduler.cpp) | [Raw Array](medium/04-task-scheduler-array.cpp) | Max-Heap + cooldown queue |

---

## Hard Problems (3)

| # | Problem | Guide & Trace | C++ Solution | Raw-Array C++ | Key Pattern |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 01 | Find Median from Data Stream (LC #295) | [Guide](hard/01-find-median-from-data-stream.md) | [Code](hard/01-find-median-from-data-stream.cpp) | [Raw Array](hard/01-find-median-from-data-stream-array.cpp) | Two Heaps (Max-Heap + Min-Heap) |
| 02 | Merge k Sorted Lists (LC #23) | [Guide](hard/02-merge-k-sorted-lists.md) | [Code](hard/02-merge-k-sorted-lists.cpp) | [Raw Array](hard/02-merge-k-sorted-lists-array.cpp) | K-way merge Min-Heap |
| 03 | IPO (LC #502) | [Guide](hard/03-ipo.md) | [Code](hard/03-ipo.cpp) | [Raw Array](hard/03-ipo-array.cpp) | Dual-heap greedy (Min capital + Max profit) |

---

## Compiling & Running Any Problem

```powershell
# Standard C++ (vector-backed custom Heap)
g++ -std=c++17 -Wall -Wextra leetcode-heaps/easy/01-kth-largest-element-in-a-stream.cpp -o kth_stream.exe
.\kth_stream.exe

# Pure Raw-Array C++ (zero STL containers)
g++ -std=c++17 -Wall -Wextra leetcode-heaps/easy/01-kth-largest-element-in-a-stream-array.cpp -o kth_stream_raw.exe
.\kth_stream_raw.exe
```

---

## Companion Resources

- **Repository Root:** [`Heap-Heap-Hooray`](../README.md) · [`heapNotes.md`](../heapNotes.md) · [`Heap-Implementation-OPTIMIZED.cpp`](../Heap-Implementation-OPTIMIZED.cpp)
- **Extended DSA Playbook:** [`heaps-dont-lie`](../heaps-dont-lie/README.md) — 34 classic Heap DSA problems (GeeksforGeeks + LeetCode)
- **Sibling Playbook:** [`HashbyHash / hashuh`](https://github.com/Llenoxinn/HashbyHash/tree/main/hashuh) — 11 LeetCode Hashing problems in this exact format
