# 01. Kth Largest Element in a Stream (LeetCode #703)

- **Difficulty:** Easy
- **Reference:** [LeetCode 703 — Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/)

---

## Problem Statement

Design a class `KthLargest` to find the `k`-th largest element in a stream of integers:
- `KthLargest(int k, nums)`: Initializes the object with `k` and the initial stream `nums`.
- `add(int val)`: Appends `val` to the stream and returns the `k`-th largest element seen so far.

---

## Pattern Recognition & Intuition

- **Why a Min-Heap (not a Max-Heap)?** To track the `k` largest elements seen so far, keep a **Min-Heap of size at most `k`**.
- Whenever the heap grows beyond size `k`, extract the minimum (root) — that value can never be in the top `k`.
- After trimming to size `k`, the **smallest element among the top `k`** sits right at the root (`getMin()`), which is the exact `k`-th largest element in $O(1)$!

---

## Step-by-Step Trace (`k = 3`, `nums = [4, 5, 8, 2]`)

1. Init inserts `4, 5, 8, 2` -> evicts `2` -> heap holds `{4, 5, 8}`, root = `4`.
2. `add(3)` -> `3 < 4` (or insert then pop `3`) -> heap `{4, 5, 8}`, returns `4`.
3. `add(5)` -> insert `5`, pop `4` -> heap `{5, 5, 8}`, returns `5`.
4. `add(10)` -> insert `10`, pop `5` -> heap `{5, 8, 10}`, returns `5`.
5. `add(9)` -> insert `9`, pop `5` -> heap `{8, 9, 10}`, returns `8`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log k)$ for initialization; $O(\log k)$ per `add(val)`.
- **Space Complexity:** $O(k)$ for the Min-Heap.

---

## Implementations

- **Standard C++:** [01-kth-largest-element-in-a-stream.cpp](01-kth-largest-element-in-a-stream.cpp)
- **Pure Raw-Array C++:** [01-kth-largest-element-in-a-stream-array.cpp](01-kth-largest-element-in-a-stream-array.cpp)
