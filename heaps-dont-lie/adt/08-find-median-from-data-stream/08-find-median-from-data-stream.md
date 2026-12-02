# 08. Find Median from Data Stream — Black-Box ADT (LC #295)

- **LeetCode Problem:** LC #295
- **Difficulty:** Hard
- **Pattern:** Two Heaps (`MaxHeap` Lower Half + `MinHeap` Upper Half, Black-Box ADT)
- **ADT Header:** [`heap_adt.hpp`](../heap_adt.hpp)
- **Reference:** [LeetCode 295 — Find Median from Data Stream](https://leetcode.com/problems/find-median-from-data-stream/)

---

## Problem Statement

Design a data structure supporting two operations over a streaming sequence of integers:
- `addNum(int num)` — Adds the integer `num` to the data structure.
- `findMedian()` — Returns the median of all elements seen so far.

### Examples

- `addNum(1)` -> `addNum(2)` -> `findMedian()` = `1.5` -> `addNum(3)` -> `findMedian()` = `2.0`

---

## Black-Box ADT Contract Used

`MedianFinder<MaxHeapADT, MinHeapADT>` composes two independent ADT parameters from [`heap_adt.hpp`](../heap_adt.hpp) using ONLY public methods:

| Method | Purpose in Solution | Complexity (`BinaryHeap`) | Complexity (`DaryHeap`, $d=4$) |
| :--- | :--- | :---: | :---: |
| `push(int val)` | Route new element into `lo` or rebalance between halves | $O(\log_2 n)$ | $O(\log_4 n)$ |
| `pop()` | Transfer boundary root between `lo` and `hi` | $O(\log_2 n)$ | $O(4 \log_4 n)$ |
| `top()` | Read `lo.top()` and `hi.top()` for median in $O(1)$ | **$O(1)$** | **$O(1)$** |
| `getSize()` | Maintain `lo.getSize() == hi.getSize()` or `hi.getSize() + 1` | $O(1)$ | $O(1)$ |

---

## Step-by-Step Thinking Process

1. **Spot the Trigger:** Continuous streaming median queries without deletion -> **Two Heaps (`MaxHeapADT lo` + `MinHeapADT hi`)**.
2. **Design:** Keep two invariants:
   - **Order invariant:** Every element in `lo` $\le$ every element in `hi`.
   - **Size invariant:** `lo.getSize()` is always equal to `hi.getSize()` (even count) or `hi.getSize() + 1` (odd count).
3. **Algorithm Blueprint (`addNum`):**
   - Push `num` into `lo`, then immediately push `lo.pop()` into `hi` (guarantees ordering).
   - If `lo.getSize() < hi.getSize()`, move `hi.pop()` back into `lo` (restores size invariant).
   - `findMedian()`: if `lo.getSize() > hi.getSize()`, return `(double)lo.top()`; else average `(long long)lo.top() + (long long)hi.top()`.

---

## Step-by-Step Dry-Run Trace

Stream: `[5, 2, 10, 4]`

| `addNum(x)` | Push `lo`, move `lo.pop()` -> `hi` | `lo < hi` Rebalance? | `lo` (Max) | `hi` (Min) | `findMedian()` |
| :---: | :--- | :--- | :--- | :--- | :---: |
| `5` | `lo` gets `5` -> moves `5` to `hi` | Yes: move `5` -> `lo` | `[5]` | `[]` | **`5.0`** |
| `2` | `lo=[5,2]` -> moves `5` to `hi` | No (`1 == 1`) | `[2]` | `[5]` | **`3.5`** |
| `10` | `lo=[10,2]` -> moves `10` to `hi` | Yes: move `5` -> `lo` | `[5, 2]` | `[10]` | **`5.0`** |
| `4` | `lo=[5,4,2]` -> moves `5` to `hi` | No (`2 == 2`) | `[4, 2]` | `[5, 10]` | **`4.5`** |

---

## `BinaryHeap` (2-ary) vs. `DaryHeap` (4-ary) Trade-Offs

| Metric | `BinaryMaxHeap` + `BinaryMinHeap` ($d=2$) | `DaryMaxHeap` + `DaryMinHeap` ($d=4$) |
| :--- | :--- | :--- |
| **`addNum` Cost** | At most 2 `push` + 2 `pop` in $O(\log_2 n)$ | At most 2 `push` + 2 `pop` in $O(\log_4 n)$ |
| **`findMedian` Cost** | $O(1)$ (`top()` only) | $O(1)$ (`top()` only) |
| **Backend Independence** | Even cross-combinations like `MedianFinder<BinaryMaxHeap<int>, DaryMinHeap<int>>` work seamlessly! | Same |

---

## Edge Cases

- **`INT_MAX` overflow on average:** `lo.top() + hi.top()` overflows 32-bit `int` when both equal `2147483647`; casting to `long long` first avoids overflow.
- **Negative stream & descending order (`[-1, -2, -3]`):** Two-step push-and-rebalance routes negative values accurately.
- **Single element:** `lo.getSize() == 1, hi.getSize() == 0` -> returns `(double)lo.top()`.

---

## Implementation

- **Black-Box ADT C++:** [08-find-median-from-data-stream.cpp](08-find-median-from-data-stream.cpp) — tests `MedianFinder<BinaryMaxHeap<int>, BinaryMinHeap<int>>` and `MedianFinder<DaryMaxHeap<int>, DaryMinHeap<int>>`.
