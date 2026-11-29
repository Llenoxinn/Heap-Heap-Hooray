# 01. Find Median from Data Stream (LeetCode #295)

- **Difficulty:** Hard
- **Reference:** [LeetCode 295 — Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/)

---

## Problem Statement

Design a data structure `MedianFinder` that supports:
- `addNum(int num)`: Adds an integer from the data stream.
- `findMedian()`: Returns the median of all elements added so far.

---

## Pattern Recognition & Intuition

- **Two Heaps (Lower Max-Heap + Upper Min-Heap):**
  - `lower` (**Max-Heap**) stores the smaller half of numbers; its root is the largest element of the lower half.
  - `upper` (**Min-Heap**) stores the larger half of numbers; its root is the smallest element of the upper half.
- **Invariants maintained after every `addNum`:**
  1. Every value in `lower` $\le$ every value in `upper`.
  2. `lower.size == upper.size` or `lower.size == upper.size + 1`.
- **Query in $O(1)$:** If `lower.size > upper.size`, median is `lower.getMax()`. Otherwise, median is `(lower.getMax() + upper.getMin()) / 2.0`.

---

## Step-by-Step Trace (`addNum(1)`, `addNum(2)`, `findMedian()`, `addNum(3)`, `findMedian()`)

1. `addNum(1)` -> `lower = {1}`, `upper = {}`.
2. `addNum(2)` -> `lower = {1}`, `upper = {2}`.
3. `findMedian()` -> `(1 + 2) / 2.0 = 1.5`.
4. `addNum(3)` -> `lower = {2, 1}`, `upper = {3}`.
5. `findMedian()` -> `lower.getMax() = 2.0`.

---

## Time & Space Complexity

- **Time Complexity:** $O(\log n)$ per `addNum`; $O(1)$ per `findMedian`.
- **Space Complexity:** $O(n)$ across both heaps.

---

## Implementations

- **Standard C++:** [01-find-median-from-data-stream.cpp](01-find-median-from-data-stream.cpp)
- **Pure Raw-Array C++:** [01-find-median-from-data-stream-array.cpp](01-find-median-from-data-stream-array.cpp)
