# 01. Kth Largest Element in an Array (LeetCode #215)

- **Difficulty:** Medium
- **Reference:** [LeetCode 215 — Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/)

---

## Problem Statement

Given an integer array `nums` and an integer `k`, return the `k`-th largest element in the array (in sorted order, not necessarily the `k`-th distinct element).

---

## Pattern Recognition & Intuition

- **Opposite-Heap Rule:** To find the `k`-th **largest** element, maintain a **Min-Heap of size `k`**.
- Insert each element into the Min-Heap; whenever `size > k`, call `extractMin()` to discard the smallest element seen so far.
- After scanning all `n` numbers, the `k` largest elements remain in the heap, and the root (`getMin()`) is the exact `k`-th largest.

---

## Step-by-Step Trace (`nums = [3, 2, 1, 5, 6, 4]`, `k = 2`)

1. Push `3`, `2` -> heap `{2, 3}`.
2. Push `1`, pop `1` -> heap `{2, 3}`.
3. Push `5`, pop `2` -> heap `{3, 5}`.
4. Push `6`, pop `3` -> heap `{5, 6}`.
5. Push `4`, pop `4` -> heap `{5, 6}`.
6. Root is `5` -> 2nd largest element.

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log k)$.
- **Space Complexity:** $O(k)$ for the Min-Heap.

---

## Implementations

- **Standard C++:** [01-kth-largest-element-in-an-array.cpp](01-kth-largest-element-in-an-array.cpp)
- **Pure Raw-Array C++:** [01-kth-largest-element-in-an-array-array.cpp](01-kth-largest-element-in-an-array-array.cpp)
