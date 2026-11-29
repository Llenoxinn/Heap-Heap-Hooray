# 05. Sliding Window Median (LeetCode #480)

- **Difficulty:** Hard
- **Reference:** [LeetCode 480 — Sliding Window Median](https://leetcode.com/problems/sliding-window-median/)

---

## Problem Statement

Given an integer array `nums` and a window size `k`, slide a window of size `k` from left to right across `nums` one position at a time, and return the median of every window.

---

## Pattern Recognition & Intuition

- **Two Heaps + Lazy Deletion:** Combines **LC #295 (Two Heaps)** with **lazy deletion** to remove outgoing window elements in $O(\log n)$ amortized time:
  - `lower` (**Max-Heap**) holds the smaller half; `upper` (**Min-Heap**) holds the larger half.
  - Track **logical** valid sizes `lowerSize` and `upperSize` (ignoring tombstoned elements) and a `delayed[val]` counter for elements that left the window.
  - Maintain `lowerSize == upperSize` or `lowerSize == upperSize + 1`, pruning tombstoned values whenever they surface at either root.

---

## Step-by-Step Trace (`nums = [1, 3, -1, -3, 5, 3, 6, 7]`, `k = 3`)

1. `[1, 3, -1]` -> sorted `[-1, 1, 3]` -> median `1`.
2. `[3, -1, -3]` -> sorted `[-3, -1, 3]` -> median `-1`.
3. `[-1, -3, 5]` -> sorted `[-3, -1, 5]` -> median `-1`.
4. `[-3, 5, 3]` -> sorted `[-3, 3, 5]` -> median `3`.
5. `[5, 3, 6]` -> sorted `[3, 5, 6]` -> median `5`.
6. `[3, 6, 7]` -> sorted `[3, 6, 7]` -> median `6`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ amortized (each element is inserted and extracted once).
- **Space Complexity:** $O(n)$ for the heaps and delayed-deletion table.

---

## Implementations

- **Standard C++:** [05-sliding-window-median.cpp](05-sliding-window-median.cpp)
- **Pure Raw-Array C++:** [05-sliding-window-median-array.cpp](05-sliding-window-median-array.cpp)
