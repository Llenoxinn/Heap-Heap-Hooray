# 05. K Closest Points to Origin — Black-Box ADT (LC #973)

- **LeetCode Problem:** LC #973
- **Difficulty:** Medium
- **Pattern:** Custom-Comparator Bounded Max-Heap of Size $K$ (Black-Box ADT)
- **ADT Header:** [`heap_adt.hpp`](../heap_adt.hpp)
- **Reference:** [LeetCode 973 — K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/)

---

## Problem Statement

Given an array of `points` where `points[i] = (x, y)` and an integer `k`, return the `k` **closest** points to the origin `(0, 0)` by Euclidean distance.

### Examples

- `points = [(1, 3), (-2, 2)], k = 1` -> `[(-2, 2)]`
- `points = [(3, 3), (5, -1), (-2, 4)], k = 2` -> `[(3, 3), (-2, 4)]`

---

## Black-Box ADT Contract Used

This solution passes a custom comparator `PointMaxCmp` as the second template parameter to `BinaryHeap<Point, PointMaxCmp>` and `DaryHeap<Point, PointMaxCmp>`, proving `HeapADT` supports arbitrary user structs and priority orders through the same public API:

| Method | Purpose in Solution | Complexity (`BinaryHeap`) | Complexity (`DaryHeap`, $d=4$) |
| :--- | :--- | :---: | :---: |
| `push(Point p)` | Admit point with `distSq = x^2 + y^2` | $O(\log_2 k)$ | $O(\log_4 k)$ |
| `top()` | Inspect farthest candidate in current `k`-set | **$O(1)$** | **$O(1)$** |
| `pop()` | Evict farthest candidate when closer point arrives | $O(\log_2 k)$ | $O(4 \log_4 k)$ |
| `getSize()` | Keep bounded size `<= k` | $O(1)$ | $O(1)$ |
| `isEmpty()` | Drain all `k` winners at the end | $O(1)$ | $O(1)$ |

---

## Step-by-Step Thinking Process

1. **Spot the Trigger:** *"K closest"* (smallest distance) -> **Opposite Heap (Max-Heap) of size `k`** keyed by squared distance `1LL * x * x + 1LL * y * y` (avoids `sqrt` floating-point drift and `int` overflow).
2. **Design:** `PointMaxCmp::isHigherPriority(a, b)` places the point with the largest `distSq` (with `(x, y)` tie-breaking) at `top()`, so `kClosest<MaxHeapADT>` works identically across any `HeapADT` instantiation.
3. **Algorithm Blueprint:**
   - For each point `p`: compute `p.distSq`.
     - If `heap.getSize() < k`, `heap.push(p)`.
     - Else if `p.distSq < heap.top().distSq`: `heap.pop()`, `heap.push(p)`.
   - Drain `!heap.isEmpty()` into `result` and reverse to return closest-first.

---

## Step-by-Step Dry-Run Trace

Input: `points = [(3, 3), (5, -1), (-2, 4)], k = 2`

| Point | `distSq` | Action | Max-Heap `(x, y : distSq)` | `top()` |
| :---: | :---: | :--- | :--- | :---: |
| `(3, 3)` | `18` | `size < 2` -> `push` | `[(3,3:18)]` | `(3, 3)` |
| `(5, -1)` | `26` | `size < 2` -> `push` | `[(5,-1:26), (3,3:18)]` | `(5, -1)` |
| `(-2, 4)` | `20` | `20 < 26` -> `pop`, `push` | `[(-2,4:20), (3,3:18)]` | `(-2, 4)` |

Drain (`(-2, 4)`, `(3, 3)`) -> Reverse -> **`[(3, 3), (-2, 4)]`**.

---

## `BinaryHeap` (2-ary) vs. `DaryHeap` (4-ary) Trade-Offs

| Metric | `BinaryHeap<Point, PointMaxCmp>` ($d=2$) | `DaryHeap<Point, PointMaxCmp>` ($d=4$) |
| :--- | :--- | :--- |
| **Struct Copy Cost** | Moves `Point` (16 bytes) up to $\log_2 k$ times per `push` | Moves `Point` only $\log_4 k$ times per `push` (smaller write traffic) |
| **Total Time** | $O(n \log_2 k)$ | $O(n \log_4 k)$ |
| **Comparator Reuse** | Same `PointMaxCmp` struct plugs cleanly into both classes | Same |

---

## Edge Cases

- **`k <= 0` or empty input:** Return empty vector immediately without querying `top()`.
- **Large coordinates (`10^4` or `10^5`):** `1LL * x * x + 1LL * y * y` prevents 32-bit overflow.
- **Distance ties:** Deterministic tie-breaker `(distSq, x, y)` ensures both heap backends keep identical winners.

---

## Implementation

- **Black-Box ADT C++:** [05-k-closest-points-to-origin.cpp](05-k-closest-points-to-origin.cpp) — tests `BinaryHeap<Point, PointMaxCmp>` and `DaryHeap<Point, PointMaxCmp>`.
