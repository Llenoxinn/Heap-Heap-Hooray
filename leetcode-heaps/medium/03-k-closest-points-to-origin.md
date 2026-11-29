# 03. K Closest Points to Origin (LeetCode #973)

- **Difficulty:** Medium
- **Reference:** [LeetCode 973 — K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/)

---

## Problem Statement

Given an array of points `points[i] = [x_i, y_i]` on the X-Y plane and an integer `k`, return the `k` closest points to the origin `(0, 0)` in any order.

---

## Pattern Recognition & Intuition

- **Avoid `sqrt`:** Euclidean distance $\sqrt{x^2 + y^2}$ is strictly monotonic with squared distance $d^2 = x^2 + y^2$, so comparing `long long` squared distances is exact and faster.
- **Opposite-Heap Rule:** To keep the `k` **smallest** distances, maintain a **Max-Heap of size `k`**.
- Whenever the heap size exceeds `k`, pop the farthest point at the root. The `k` points left in the heap are the closest.

---

## Step-by-Step Trace (`points = [[3, 3], [5, -1], [-2, 4]]`, `k = 2`)

1. `[3, 3]` -> $d^2 = 18$ -> heap `{18}`.
2. `[5, -1]` -> $d^2 = 26$ -> heap `{26, 18}`.
3. `[-2, 4]` -> $d^2 = 20$ -> insert `20`, size 3 > 2 -> pop `26` (`[5, -1]`).
4. Remaining: `[-2, 4]` ($20$) and `[3, 3]` ($18$).

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log k)$.
- **Space Complexity:** $O(k)$ for the Max-Heap.

---

## Implementations

- **Standard C++:** [03-k-closest-points-to-origin.cpp](03-k-closest-points-to-origin.cpp)
- **Pure Raw-Array C++:** [03-k-closest-points-to-origin-array.cpp](03-k-closest-points-to-origin-array.cpp)
