# 01. Find Median from Data Stream (LeetCode #295)

- **Difficulty:** Hard
- **Pattern:** Two Heaps (Lower Max-Heap + Upper Min-Heap)
- **Reference:** [LeetCode 295 — Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/)

---

## 1. Problem Statement

Design a class `MedianFinder` that accepts a stream of integers one at a time and supports:
- `addNum(int num)`: Adds `num` to the data structure.
- `findMedian()`: Returns the **median** of all numbers added so far (the middle value if odd count, or the average of the two middle values if even count).

**Example:**
- `addNum(1)`, `addNum(2)` -> `findMedian()` = **`1.5`**
- `addNum(3)` -> `findMedian()` = **`2.0`**

---

## 2. How to Approach This Problem (Mental Model)

### Brute Force First (Why It's Too Slow)
Keeping a sorted array requires $O(n)$ shifting on every `addNum()` (insertion sort), or $O(n \log n)$ re-sorting on every `findMedian()`.

### The "Aha!" Moment (Split the Sorted Array in Half!)
Ask yourself: **To compute the median of a sorted array, which elements do you actually look at?**
- **ONLY the two elements right at the middle border!**
- You do NOT need the left half sorted, and you do NOT need the right half sorted — you ONLY need:
  1. The **largest** element of the **lower half** (sits right at the left edge of the middle).
  2. The **smallest** element of the **upper half** (sits right at the right edge of the middle).

```text
  [  lower half (Max-Heap)  ]  |  [  upper half (Min-Heap)  ]
             root = max(lower) ^  ^ root = min(upper)
                         THE MEDIAN LIVES HERE!
```

### Min-Heap vs. Max-Heap Decision Rule
- **Lower half -> Max-Heap (`lower`):** exposes its largest element at the root in $O(1)$.
- **Upper half -> Min-Heap (`upper`):** exposes its smallest element at the root in $O(1)$.

### The Clean 3-Line `addNum` Balancing Trick
Instead of writing messy `if/else` cases checking whether `num <= lower.getMax()`, use this rock-solid 3-step pipeline:
1. Always insert `num` into `lower`.
2. Move `lower.extractMax()` into `upper` — this **guarantees** every element in `lower <=` every element in `upper`!
3. If `upper.getSize() > lower.getSize()`, move `upper.extractMin()` back into `lower` — this **guarantees** `lower` always has either the same size as `upper`, or exactly 1 more element!

### Key Invariants & Edge Cases
- **Ordering Invariant:** `lower.getMax() <= upper.getMin()` at all times.
- **Size Invariant:** `lower.getSize() == upper.getSize()` (even total) OR `lower.getSize() == upper.getSize() + 1` (odd total).
- **`findMedian()` in $O(1)$:**
  - If `lower.getSize() > upper.getSize()`, return `(double)lower.getMax()`.
  - Else return `(lower.getMax() + upper.getMin()) / 2.0`.

---

## 3. Detailed Step-by-Step Trace

Input stream: `1`, `2`, `3`, `10`, `5`

| Step | `addNum(x)` | 1. Push to `lower` | 2. Move max -> `upper` | 3. Rebalance (`upper > lower`)? | `lower` (Max-Heap) | `upper` (Min-Heap) | `findMedian()` |
| :---: | :---: | :--- | :--- | :---: | :--- | :--- | :---: |
| 1 | `1` | `[1]` | `lower=[]`, `upper=[1]` | Yes: move `1` -> `lower` | `[1]` (root `1`) | `[]` | `1.0` |
| 2 | `2` | `[2, 1]` | `lower=[1]`, `upper=[2]` | No (`1 == 1`) | `[1]` (root `1`) | `[2]` (root `2`) | **`1.5`** |
| 3 | `3` | `[3, 1]` | `lower=[1]`, `upper=[2, 3]` | Yes: move `2` -> `lower` | `[2, 1]` (root `2`) | `[3]` (root `3`) | **`2.0`** |
| 4 | `10` | `[10, 2, 1]` | `lower=[2, 1]`, `upper=[3, 10]` | No (`2 == 2`) | `[2, 1]` (root `2`) | `[3, 10]` (root `3`) | **`2.5`** |
| 5 | `5` | `[5, 2, 1]` | `lower=[2, 1]`, `upper=[3, 5, 10]` | Yes: move `3` -> `lower` | `[3, 2, 1]` (root `3`) | `[5, 10]` (root `5`) | **`3.0`** |

---

## 4. Time & Space Complexity

- **`addNum` Time:** $O(\log n)$ — at most 2 inserts and 2 extracts across heaps of size $\approx n/2$.
- **`findMedian` Time:** $O(1)$ — just peeks at the two roots!
- **Space Complexity:** $O(n)$ — every number in the stream is stored in exactly one of the two heaps.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #480 — Sliding Window Median** (this exact Two-Heaps engine + lazy deletion to remove elements leaving the window!)
- **LC #502 — IPO** (another Dual-Heap pattern: Min-Heap + Max-Heap working together)

---

## 6. Implementations

- **Standard C++:** [01-find-median-from-data-stream.cpp](01-find-median-from-data-stream.cpp) — custom `MaxHeap` + custom `MinHeap` backed by `std::vector`.
- **Pure Raw-Array C++:** [01-find-median-from-data-stream-array.cpp](01-find-median-from-data-stream-array.cpp) — zero STL containers; both heaps use fixed-size `int items[MAX]`.
