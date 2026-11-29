# 06. Kth Smallest Element in a Sorted Matrix (LeetCode #378)

- **Difficulty:** Medium
- **Reference:** [LeetCode 378 — Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)

---

## Problem Statement

Given an `n x n` matrix where each row and column is sorted in ascending order, return the `k`-th smallest element in the matrix.

---

## Pattern Recognition & Intuition

- **2D K-Way Merge:** Each row is already a sorted list!
- Seed a **Min-Heap** with the first element of the first `min(n, k)` rows: `(matrix[r][0], r, 0)`.
- Pop the minimum element `k` times. After popping `(val, r, c)`, push `(matrix[r][c + 1], r, c + 1)` if `c + 1 < n`.
- The `k`-th popped value is the answer.

---

## Step-by-Step Trace (`matrix = [[1, 5, 9], [10, 11, 13], [12, 13, 15]]`, `k = 8`)

1. Seed heap: `(1, 0, 0)`, `(10, 1, 0)`, `(12, 2, 0)`.
2. Pop order: `1` -> `5` -> `9` -> `10` -> `11` -> `12` -> `13` -> **`13`** (8th).

---

## Time & Space Complexity

- **Time Complexity:** $O((m + k) \log m)$ where $m = \min(n, k)$.
- **Space Complexity:** $O(\min(n, k))$ for the Min-Heap.

---

## Implementations

- **Standard C++:** [06-kth-smallest-element-in-a-sorted-matrix.cpp](06-kth-smallest-element-in-a-sorted-matrix.cpp)
- **Pure Raw-Array C++:** [06-kth-smallest-element-in-a-sorted-matrix-array.cpp](06-kth-smallest-element-in-a-sorted-matrix-array.cpp)
