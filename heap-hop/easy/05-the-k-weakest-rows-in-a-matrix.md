# 05. The K Weakest Rows in a Matrix (LeetCode #1337)

- **Difficulty:** Easy
- **Reference:** [LeetCode 1337 — The K Weakest Rows in a Matrix](https://leetcode.com/problems/the-k-weakest-rows-in-a-matrix/)

---

## Problem Statement

Given an `m x n` binary matrix `mat` where `1`s (soldiers) appear strictly before `0`s (civilians) in each row, row `i` is **weaker** than row `j` if it has fewer soldiers, or the same number of soldiers with `i < j`. Return the indices of the `k` weakest rows ordered from weakest to strongest.

---

## Pattern Recognition & Intuition

- **Opposite-Heap + Custom Tie-Breaker:** To keep the `k` **weakest** (smallest) rows, maintain a **Max-Heap of size `k`** ordered by `(soldiers, rowIndex)` — where the *stronger* row (more soldiers, or larger `rowIndex` on tie) sits at the root.
- Whenever `heap.size > k`, evict the strongest row at the root.
- Pop the remaining `k` rows from the Max-Heap into the result array from back (`k - 1`) to front (`0`) so they end up sorted weakest-to-strongest.

---

## Step-by-Step Trace (`k = 3`, row soldier counts `[2, 4, 1, 2, 5]`)

1. Push `(2, 0)`, `(4, 1)`, `(1, 2)` -> Max-Heap root is `(4, 1)`.
2. Push `(2, 3)` -> pop `(4, 1)` -> heap holds `{(2, 3), (2, 0), (1, 2)}`.
3. Push `(5, 4)` -> pop `(5, 4)` -> heap holds `{(2, 3), (2, 0), (1, 2)}`.
4. Extract in reverse into result -> `[2, 0, 3]`.

---

## Time & Space Complexity

- **Time Complexity:** $O(m \log n + m \log k)$ (binary search each row's soldier count + heap ops).
- **Space Complexity:** $O(k)$ for the Max-Heap.

---

## Implementations

- **Standard C++:** [05-the-k-weakest-rows-in-a-matrix.cpp](05-the-k-weakest-rows-in-a-matrix.cpp)
- **Pure Raw-Array C++:** [05-the-k-weakest-rows-in-a-matrix-array.cpp](05-the-k-weakest-rows-in-a-matrix-array.cpp)
