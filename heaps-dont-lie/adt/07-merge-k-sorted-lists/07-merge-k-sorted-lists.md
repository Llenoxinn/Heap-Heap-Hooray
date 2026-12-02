# 07. Merge k Sorted Lists — Black-Box ADT (LC #23)

- **LeetCode Problem:** LC #23
- **Difficulty:** Hard
- **Pattern:** K-Way Merge Min-Heap (Index-Based, Zero `Node*`, Black-Box ADT)
- **ADT Header:** [`heap_adt.hpp`](../heap_adt.hpp)
- **Reference:** [LeetCode 23 — Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/)

---

## Problem Statement

You are given `k` sorted lists of integers in ascending order. Merge all `k` lists into a single sorted list and return it.

*(Here lists are represented cleanly as index-addressed `vector<vector<int>>` sequences without raw `Node*` pointers, adhering strictly to the repository's pointer-free helper rule.)*

### Examples

- `lists = [[1, 4, 5], [1, 3, 4], [2, 6]]` -> `[1, 1, 2, 3, 4, 4, 5, 6]`
- `lists = []` -> `[]`
- `lists = [[]]` -> `[]`

---

## Black-Box ADT Contract Used

`mergeKLists<MinHeapADT>` passes a custom `EntryMinCmp` comparator to `BinaryHeap<ListEntry, EntryMinCmp>` and `DaryHeap<ListEntry, EntryMinCmp>` and uses ONLY public methods from [`heap_adt.hpp`](../heap_adt.hpp):

| Method | Purpose in Solution | Complexity (`BinaryHeap`) | Complexity (`DaryHeap`, $d=4$) |
| :--- | :--- | :---: | :---: |
| `push(ListEntry e)` | Seed frontier heads and push successor `elemIdx + 1` | $O(\log_2 k)$ | $O(\log_4 k)$ |
| `pop()` | Extract globally smallest current frontier element | $O(\log_2 k)$ | $O(4 \log_4 k)$ |
| `isEmpty()` | Continue merging until all $k$ frontiers are exhausted | $O(1)$ | $O(1)$ |

---

## Step-by-Step Thinking Process

1. **Spot the Trigger:** Merging `k` already-sorted streams -> **K-Way Merge Min-Heap** keeping **at most `k` active frontier elements** (one head per non-empty list).
2. **Design:** Store `ListEntry{val, listIdx, elemIdx}` so popping an element immediately tells us which list (`listIdx`) and next index (`elemIdx + 1`) to pull from next—completely avoiding `Node*` pointers.
3. **Algorithm Blueprint:**
   - For each non-empty list `i = 0 .. k - 1`: `heap.push({lists[i][0], i, 0})`.
   - While `!heap.isEmpty()`:
     - Pop `e = heap.pop()`.
     - Append `e.val` to `merged`.
     - If `e.elemIdx + 1 < (int)lists[e.listIdx].size()`:
       `heap.push({lists[e.listIdx][e.elemIdx + 1], e.listIdx, e.elemIdx + 1})`.
   - Return `merged`.

---

## Step-by-Step Dry-Run Trace

Input: `lists = [[1, 4, 5], [1, 3, 4], [2, 6]]`

Initial frontier in Min-Heap: `(1, L0[0]), (1, L1[0]), (2, L2[0])`

| Step | Popped `(val, L[idx])` | `merged` After | Pushed Successor |
| :---: | :---: | :--- | :---: |
| 1 | `(1, L0[0])` | `[1]` | `(4, L0[1])` |
| 2 | `(1, L1[0])` | `[1, 1]` | `(3, L1[1])` |
| 3 | `(2, L2[0])` | `[1, 1, 2]` | `(6, L2[1])` |
| 4 | `(3, L1[1])` | `[1, 1, 2, 3]` | `(4, L1[2])` |
| 5 | `(4, L0[1])` | `[1, 1, 2, 3, 4]` | `(5, L0[2])` |
| 6 | `(4, L1[2])` | `[1, 1, 2, 3, 4, 4]` | *(L1 done)* |
| 7 | `(5, L0[2])` | `[1, 1, 2, 3, 4, 4, 5]` | *(L0 done)* |
| 8 | `(6, L2[1])` | `[1, 1, 2, 3, 4, 4, 5, 6]` | *(L2 done)* |

---

## `BinaryHeap` (2-ary) vs. `DaryHeap` (4-ary) Trade-Offs

| Metric | `BinaryHeap<ListEntry, EntryMinCmp>` | `DaryHeap<ListEntry, EntryMinCmp>` |
| :--- | :--- | :--- |
| **Total Time ($N$ total elems)** | $O(N \log_2 k)$ | $O(N \log_4 k)$ |
| **Auxiliary Space** | $O(k)$ frontier entries | $O(k)$ frontier entries |
| **Push vs. Pop Balance** | Equal number of `push` and `pop` calls ($N$ each) | Fewer tree levels (`log_4 k`) with 4-child contiguous cache line scans |

---

## Edge Cases

- **Empty `lists` (`[]`) or lists containing empty lists (`[[], [1], []]`):** Skip `lists[i].empty()` during seeding.
- **Single list (`[[1, 2, 3]]`):** Heap stays size `1` -> $O(N)$ linear passthrough.
- **Negative numbers & unequal list lengths:** Guard `e.elemIdx + 1 < (int)lists[e.listIdx].size()` cleanly.

---

## Implementation

- **Black-Box ADT C++:** [07-merge-k-sorted-lists.cpp](07-merge-k-sorted-lists.cpp) — tests `BinaryHeap<ListEntry, EntryMinCmp>` and `DaryHeap<ListEntry, EntryMinCmp>`.
