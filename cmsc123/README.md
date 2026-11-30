# CMSC 123 — Heap Long Exam Reviewer (Implementation + Application)

A targeted exam-prep module modeled directly after the **two-part CMSC 123 Long Exam** format:

1. **Part 1 — Implementation (50 pts):** Implementing modified, twisted, or constrained versions of the Binary Heap data structure itself (no STL containers, strict time/space bounds, forbidden helper calls, extra tracked invariants, or multi-structure packing inside a single array).
2. **Part 2 — Application (50 pts):** Solving algorithmic and story-based problems using **ONLY the public Heap ADT operations** given in the exam table — never touching `private` internals like `items[]` — plus full **time-complexity explanations** comparing Heap vs. Array vs. Linked List.

All `.cpp` files:
- Follow [`Heap-Implementation-OPTIMIZED.cpp`](../Heap-Implementation-OPTIMIZED.cpp) (1-indexed raw array `items[MAX]`, `int size`, zero STL containers, no globals, no `const`, no `static`, no `Node*` parameters).
- Compile cleanly with `g++ -std=c++17 -Wall -Wextra -Werror` and include runnable `main()` test suites.

---

## Allowed Heap ADT Table (For Part 2: Application)

In **Part 2**, treat `MinHeap` / `MaxHeap` as a **black box**. You may **ONLY** call these public ADT methods:

| `MinHeap` ADT | `MaxHeap` ADT | Time Complexity |
| :--- | :--- | :---: |
| `insert(int x)` | `insert(int x)` | $O(\log n)$ |
| `getMin()` | `getMax()` | $O(1)$ |
| `extractMin()` | `extractMax()` | $O(\log n)$ |
| `remove()` | `remove()` | $O(\log n)$ |
| `decreaseKey(int i, int newVal)` | `increaseKey(int i, int newVal)` | $O(\log n)$ |
| `isEmpty()` | `isEmpty()` | $O(1)$ |
| `getSize()` | `getSize()` | $O(1)$ |

> **Exam Rule of Thumb:** If you write `h.items[1]` inside a Part 2 Application function, you lose points! Always use `h.getMin()`, `h.extractMin()`, `h.insert(...)`, `h.isEmpty()`, `h.getSize()`.

---

## Part 1 — Twisted & Constrained Heap Implementations (6)

| # | Problem (Professor's Twist) | Guide & Trace | C++ Solution | Constraints |
| :---: | :--- | :--- | :--- | :--- |
| 01 | `insertNoDuplicates(int x)` — Unique-Element Min-Heap | [Guide](part1-implementation/01-insert-no-duplicates.md) | [Code](part1-implementation/01-insert-no-duplicates.cpp) | $O(n)$ worst time, $O(1)$ extra space |
| 02 | `deleteAt(int index)` — Arbitrary Deletion Without Calling `remove()` / `extractMin()` | [Guide](part1-implementation/02-delete-at-index.md) | [Code](part1-implementation/02-delete-at-index.cpp) | $O(\log n)$ time, $O(1)$ space, no calling `remove()` |
| 03 | `DualHeap` — Two Heaps (Min-Heap + Max-Heap) Inside One Single Array | [Guide](part1-implementation/03-dual-heap-single-array.md) | [Code](part1-implementation/03-dual-heap-single-array.cpp) | Complete `private:` + $O(\log n)$ `insert`/`extract` |
| 04 | `TrackedMinHeap` — Min-Heap Maintaining `maxVal` & `sum` Invariants | [Guide](part1-implementation/04-tracked-min-heap.md) | [Code](part1-implementation/04-tracked-min-heap.cpp) | Keep `sum` & `maxVal` updated after every op |
| 05 | `buildHeap(int arr[], int n)` & `isValidMinHeap()` — Without Calling `insert()` | [Guide](part1-implementation/05-build-heap-and-validate.md) | [Code](part1-implementation/05-build-heap-and-validate.cpp) | $O(n)$ bottom-up time, $O(1)$ extra space |
| 06 | `changeKey(int i, int newVal)` & `mergeHeaps(Heap& other)` | [Guide](part1-implementation/06-change-key-and-merge.md) | [Code](part1-implementation/06-change-key-and-merge.cpp) | $O(\log n)$ key update, $O(n+m)$ merge |

---

## Part 2 — Pure-ADT Heap Applications & Complexity Analysis (6)

| # | Problem (ADT-Only Application) | Guide & Trace | C++ Solution | Key Skill Tested |
| :---: | :--- | :--- | :--- | :--- |
| 01 | Remove Duplicates & Check Uniqueness Using Only Heap ADT + Complexity Analysis | [Guide](part2-application/01-deduplicate-and-complexity.md) | [Code](part2-application/01-deduplicate-and-complexity.cpp) | ADT draining + Heap vs. Array vs. Linked List complexity |
| 02 | Non-Destructive K-th Smallest Using Only Heap ADT | [Guide](part2-application/02-kth-smallest-non-destructive.md) | [Code](part2-application/02-kth-smallest-non-destructive.cpp) | Preserving original ADT via auxiliary Heap |
| 03 | Minimum Cost to Connect Ropes (Story Problem — Greedy ADT) | [Guide](part2-application/03-connect-ropes-adt.md) | [Code](part2-application/03-connect-ropes-adt.cpp) | Repeated `extractMin` + `insert` via ADT only |
| 04 | ER Hospital Triage Queue (Priority Scheduling Story Problem) | [Guide](part2-application/04-er-triage-adt.md) | [Code](part2-application/04-er-triage-adt.cpp) | Modeling priority events with `MinHeap` ADT |
| 05 | Sort a `k`-Sorted (Nearly Sorted) Array Using Only Heap ADT | [Guide](part2-application/05-nearly-sorted-adt.md) | [Code](part2-application/05-nearly-sorted-adt.cpp) | Sliding window size $k+1$ + $O(n \log k)$ proof |
| 06 | Running Median Using Two Heap ADTs + Structure Comparison | [Guide](part2-application/06-running-median-adt.md) | [Code](part2-application/06-running-median-adt.cpp) | Combining `MaxHeap` + `MinHeap` ADTs only |

---

## Practice Under Real Exam Conditions

- **[100-Point Mock Long Exam](mock-exam.md)** — Formatted just like a real CMSC 123 paper (50 pts Part 1 + 50 pts Part 2), with point breakdowns, constraints, and links to solutions.

---

## How to Spot & Survive Exam Constraints

1. **"Constant space only ($O(1)$)"**: Do NOT allocate a temporary array of size `n` or use recursion of depth $O(n)$ (note: iterative `while`-loop `heapifyUp`/`minHeapify` uses $O(1)$ space, whereas recursive `minHeapify` uses $O(\log n)$ call-stack space!).
2. **"Not allowed to call any other operation"**: Inline the percolation / index logic directly inside the required method instead of delegating to `remove()` or `insert()`.
3. **"Complete the class declaration"**: Think carefully about what `private` fields make the required time complexity possible (e.g., `size1`, `size2` for a Dual Heap; `sum`, `maxVal` for a Tracked Heap).
4. **"What is the time complexity if implemented using X, Y, Z? Explain in full."**: Always state the cost of **each ADT call inside your loop**, multiply by the **number of loop iterations**, and simplify to Big-O for **every** requested underlying implementation.
