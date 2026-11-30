# 02. Merge k Sorted Lists (LeetCode #23)

- **Difficulty:** Hard
- **Pattern:** K-Way Merge Min-Heap Frontier
- **Reference:** [LeetCode 23 — Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/)

---

## 1. Problem Statement

You are given `k` sorted lists (each sorted in ascending order). Merge all `k` lists into **one single sorted list** and return it.

**Example:**
- `lists = [[1, 4, 5], [1, 3, 4], [2, 6]]` -> **`[1, 1, 2, 3, 4, 4, 5, 6]`**.

---

## 2. How to Approach This Problem (Mental Model)

### Brute Force First (Why It's Suboptimal)
1. **Dump & Sort:** Collect all `N` nodes and sort them -> $O(N \log N)$ (ignores that each list is already sorted!).
2. **Linear Frontier Scan:** Keep `k` pointers (one per list) and scan all `k` heads to pick the smallest -> $O(N \cdot k)$, too slow when `k` is large!

### The "Aha!" Moment (Put the `k` List Heads in a Min-Heap!)
At any step of merging `k` sorted lists, where can the next globally smallest element possibly be?
- **It MUST be the current front (head) of one of the `k` lists!**
- Instead of scanning all `k` heads linearly ($O(k)$), keep those `k` active heads inside a **Min-Heap**!
- Finding and removing the smallest head now takes **$O(\log k)$** instead of $O(k)$.
- As soon as you pop a node from list `L`, immediately push the **next** node from list `L` into the heap to keep the frontier full!

### Min-Heap vs. Max-Heap Decision Rule
- We are building the merged output in **ascending (smallest-first)** order -> **Min-Heap**.

### Step-by-Step Algorithm (Plain English)
1. Create an empty `MinHeap`.
2. For each list `i` from `0` to `k - 1`:
   - If list `i` is non-empty, insert its first element into the `MinHeap`.
3. While `!heap.isEmpty()`:
   - Pop the minimum frontier node `cur`.
   - Append `cur.val` to the merged output.
   - If `cur` has a next element in its list, insert that next element into the `MinHeap`.
4. Return the merged list.

### Key Invariants & Edge Cases
- **Invariant:** The heap contains at most **1 node per list** (size $\le k$) at all times.
- **Empty lists inside `lists`:** Always check that a list is non-empty before seeding its head!
- **`k = 0` or all lists empty:** Heap starts empty, loop doesn't run -> returns empty list cleanly.
- **No `Node*` parameters in raw-array version:** Our `-array.cpp` implements an index-based `LinkedListPool` (`int val[MAX_NODES], int nextNode[MAX_NODES]`) where list pointers are plain integer indices (`-1` = null), matching our no-STL, no-`Node*` constraints!

---

## 3. Detailed Step-by-Step Trace

Input: `L0 = [1, 4, 5]`, `L1 = [1, 3, 4]`, `L2 = [2, 6]`

Initial Min-Heap frontier: `(1, L0)`, `(1, L1)`, `(2, L2)`

| Step | Pop Min | Append to Output | Push Next from Same List | Min-Heap Frontier After Step |
| :---: | :---: | :--- | :---: | :--- |
| 1 | `(1, L0)` | `[1]` | `(4, L0)` | `(1, L1), (2, L2), (4, L0)` |
| 2 | `(1, L1)` | `[1, 1]` | `(3, L1)` | `(2, L2), (3, L1), (4, L0)` |
| 3 | `(2, L2)` | `[1, 1, 2]` | `(6, L2)` | `(3, L1), (4, L0), (6, L2)` |
| 4 | `(3, L1)` | `[1, 1, 2, 3]` | `(4, L1)` | `(4, L0), (4, L1), (6, L2)` |
| 5 | `(4, L0)` | `[1, 1, 2, 3, 4]` | `(5, L0)` | `(4, L1), (5, L0), (6, L2)` |
| 6 | `(4, L1)` | `[1, 1, 2, 3, 4, 4]` | *(L1 done)* | `(5, L0), (6, L2)` |
| 7 | `(5, L0)` | `[1, 1, 2, 3, 4, 4, 5]` | *(L0 done)* | `(6, L2)` |
| 8 | `(6, L2)` | `[1, 1, 2, 3, 4, 4, 5, 6]` | *(L2 done)* | `[]` |

Final Output: **`[1, 1, 2, 3, 4, 4, 5, 6]`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(N \log k)$ where $N$ is the total number of elements across all `k` lists — every element enters and leaves the heap exactly once, and heap size never exceeds `k`.
- **Space Complexity:** $O(k)$ for the Min-Heap frontier (plus $O(N)$ for the merged output).

---

## 5. Pattern Transfer (Related LeetCode Problems)

This **K-Way Merge Frontier** is one of the highest-ROI patterns in all of LeetCode:
- **LC #378 — Kth Smallest Element in a Sorted Matrix** (each matrix row is a sorted list)
- **LC #373 — Find K Pairs with Smallest Sums** (implicit K-way merge)
- **LC #632 — Smallest Range Covering Elements from K Lists** (same frontier + track `currMax`)

---

## 6. Implementations

- **Standard C++:** [02-merge-k-sorted-lists.cpp](02-merge-k-sorted-lists.cpp) — custom `MinHeap` of `FrontierNode { val, listIdx, elemIdx }`.
- **Pure Raw-Array C++:** [02-merge-k-sorted-lists-array.cpp](02-merge-k-sorted-lists-array.cpp) — zero STL containers; uses an index-based `LinkedListPool` (no `Node*` pointers) and raw-array `MinHeap`.
