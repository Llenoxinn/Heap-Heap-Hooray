# Part 1 — 01. `insertNoDuplicates(int x)` (Unique-Element Min-Heap)

- **Exam Part:** Part 1 — Implementation (Twisted `insert`)
- **Exam Parallel:** Direct Heap analogue of *Exam 1A (`list::insert` sorted without duplicates, $O(n)$ time, $O(1)$ space)*
- **Constraints:** $O(n)$ worst-case time, **$O(1)$ auxiliary space**, no STL containers

---

## 1. Problem Statement

Implement `bool MinHeap::insertNoDuplicates(int x)` for a 1-indexed array-based `MinHeap` (`items[1..size]`, capacity `MAX`):
- If the heap is full (`size >= MAX - 1`) **or** `x` is already present in the heap, do **not** insert `x` and return `false`.
- Otherwise, insert `x`, restore the Min-Heap property, and return `true`.

---

## 2. How to Approach This Problem (Exam Mental Model)

### The Professor's Trap
Students often think: *"A heap is a tree, so searching for `x` must be $O(\log n)$ like a BST!"*
- **FALSE!** A Binary Heap is **NOT** a Binary Search Tree! Left and right children have **no** ordering relative to each other — only `parent <= child` holds.
- Therefore, checking if `x` already exists in a Min-Heap takes **$O(n)$ worst-case time** (which is why the exam specifically says *"should run in linear time at the worst and consume constant space only"*!).

### Can We Do Any Pruning?
Even if you scan `items[1..size]` linearly:
- **Fast-fail check:** If `size > 0 && x < items[1]`, then `x` is strictly smaller than the minimum of the entire heap — so `x` **cannot** possibly be a duplicate! You can skip the scan and insert immediately in $O(\log n)$!
- Otherwise, scan `i = 1 .. size`: if `items[i] == x`, return `false`.
- If not found, place `x` at `items[++size]` and **percolate up** iteratively (`while (curr / 2 > 0 && x < items[curr / 2])`) using **$O(1)$ space**.

### Key Invariants & Edge Cases
- **Check full BEFORE or AFTER duplicate?** Always check capacity `if (size >= MAX - 1) return false;` — wait: even if full, returning `false` is right in both cases (can't insert!).
- **Empty heap (`size == 0`):** Loop `1..0` doesn't run, places `x` at `items[1]`, `curr / 2 == 0` stops immediately -> returns `true`.
- **Duplicate at the root (`x == items[1]`):** Caught on `i = 1` immediately!

---

## 3. Detailed Step-by-Step Trace

Start with empty `MinHeap`:

| Call | Fast-Fail `x < items[1]`? | Linear Scan (`1..size`) | Action | `items[1..size]` | Return |
| :--- | :---: | :--- | :--- | :--- | :---: |
| `insertNoDuplicates(20)` | Empty | None | Place at `1` | `[20]` | `true` |
| `insertNoDuplicates(10)` | Yes (`10 < 20`) | Skipped! | Place at `2`, percolate up -> `1` | `[10, 20]` | `true` |
| `insertNoDuplicates(30)` | No (`30 >= 10`) | `10`, `20` (not found) | Place at `3` | `[10, 20, 30]` | `true` |
| `insertNoDuplicates(20)` | No (`20 >= 10`) | `10`, **`20` MATCH!** | Reject! | `[10, 20, 30]` | **`false`** |
| `insertNoDuplicates(5)` | Yes (`5 < 10`) | Skipped! | Place at `4`, percolate `4->2->1` | `[5, 10, 30, 20]` | `true` |

---

## 4. Time & Space Complexity (Exam Answer Format)

- **Time Complexity:** **$O(n)$ worst-case** — checking for duplicates requires scanning up to `size` elements in `items[1..size]` because a heap does not maintain BST ordering across siblings/subtrees. Percolating up takes $O(\log n)$, so total is $O(n + \log n) = O(n)$. *(Best case $O(\log n)$ when `x < items[1]`.)*
- **Space Complexity:** **$O(1)$ auxiliary space** — uses only scalar loop/index variables (`i`, `curr`, `x`), no extra arrays or recursion.

---

## 5. Implementation

- **Pure Raw-Array C++:** [01-insert-no-duplicates.cpp](01-insert-no-duplicates.cpp)
