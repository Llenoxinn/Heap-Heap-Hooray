# 02. Merge k Sorted Lists (LeetCode #23)

- **Difficulty:** Hard
- **Reference:** [LeetCode 23 — Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/)

---

## Problem Statement

Given `k` sorted lists (in ascending order), merge all of them into one sorted list and return it.

---

## Pattern Recognition & Intuition

- **K-Way Merge Frontier:** At any moment, the next smallest element globally must be the **head (current front)** of one of the `k` lists.
- Push the first element `(value, listIndex, elemIndex)` of each non-empty list into a **Min-Heap** of size at most `k`.
- Repeatedly extract the minimum entry, append its value to the merged output, and push the next element from that same list if one exists.

---

## Step-by-Step Trace (`lists = [[1, 4, 5], [1, 3, 4], [2, 6]]`)

1. Initial frontier: `(1, L0, 0)`, `(1, L1, 0)`, `(2, L2, 0)`.
2. Pop `1` (L0) -> push `4` (L0). Merged: `[1]`.
3. Pop `1` (L1) -> push `3` (L1). Merged: `[1, 1]`.
4. Pop `2` (L2) -> push `6` (L2). Merged: `[1, 1, 2]`.
5. Continue until heap is empty -> `[1, 1, 2, 3, 4, 4, 5, 6]`.

---

## Time & Space Complexity

- **Time Complexity:** $O(N \log k)$ where $N$ is the total number of elements across all `k` lists.
- **Space Complexity:** $O(k)$ for the Min-Heap frontier (plus $O(N)$ for the output).

---

## Implementations

- **Standard C++:** [02-merge-k-sorted-lists.cpp](02-merge-k-sorted-lists.cpp)
- **Pure Raw-Array C++:** [02-merge-k-sorted-lists-array.cpp](02-merge-k-sorted-lists-array.cpp)
