# 07. Find K Pairs with Smallest Sums (LeetCode #373)

- **Difficulty:** Medium
- **Reference:** [LeetCode 373 — Find K Pairs with Smallest Sums](https://leetcode.com/problems/find-k-pairs-with-smallest-sums/)

---

## Problem Statement

Given two integer arrays `nums1` and `nums2` sorted in ascending order and an integer `k`, return the `k` pairs `(u, v)` with the smallest sums where `u` is from `nums1` and `v` is from `nums2`.

---

## Pattern Recognition & Intuition

- **Implicit K-Way Merge (No Visited Set Needed):** For each `i` in `0 .. min(n1, k) - 1`, the sums `nums1[i] + nums2[0], nums1[i] + nums2[1], ...` form a sorted row.
- Seed a **Min-Heap** with `(nums1[i] + nums2[0], i, 0)` for `i = 0 .. min(n1, k) - 1`.
- Repeat `k` times: pop `(sum, i, j)`, record `(nums1[i], nums2[j])`, and if `j + 1 < n2`, push `(nums1[i] + nums2[j + 1], i, j + 1)`.
- Because each row `i` only advances along `j`, no `(i, j)` pair is ever pushed twice!

---

## Step-by-Step Trace (`nums1 = [1, 7, 11]`, `nums2 = [2, 4, 6]`, `k = 3`)

1. Seed: `(3, 0, 0)`, `(9, 1, 0)`, `(13, 2, 0)`.
2. Pop `(3, 0, 0)` -> emit `[1, 2]`, push `(5, 0, 1)`.
3. Pop `(5, 0, 1)` -> emit `[1, 4]`, push `(7, 0, 2)`.
4. Pop `(7, 0, 2)` -> emit `[1, 6]`.
5. Result: `[[1, 2], [1, 4], [1, 6]]`.

---

## Time & Space Complexity

- **Time Complexity:** $O(k \log(\min(n_1, k)))$.
- **Space Complexity:** $O(\min(n_1, k))$ for the Min-Heap.

---

## Implementations

- **Standard C++:** [07-find-k-pairs-with-smallest-sums.cpp](07-find-k-pairs-with-smallest-sums.cpp)
- **Pure Raw-Array C++:** [07-find-k-pairs-with-smallest-sums-array.cpp](07-find-k-pairs-with-smallest-sums-array.cpp)
