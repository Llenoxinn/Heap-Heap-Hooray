# 03. K Closest Points to Origin (LeetCode #973)

- **Difficulty:** Medium
- **Pattern:** Opposite-Heap Top-K (Max-Heap of Size $k$ by Squared Distance)
- **Reference:** [LeetCode 973 — K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/)

---

## 1. Problem Statement

Given an array of 2D points `points[i] = [x_i, y_i]` and an integer `k`, return the **`k` closest points** to the origin `(0, 0)` by Euclidean distance $\sqrt{x^2 + y^2}$. The answer may be returned in any order.

**Example:**
- `points = [[3, 3], [5, -1], [-2, 4]]`, `k = 2` -> squared distances are `18, 26, 20` -> 2 closest are **`[[-2, 4], [3, 3]]`**.

---

## 2. How to Approach This Problem (Mental Model)

### Two Key Insights Before Writing Any Code
1. **Drop the square root!** For non-negative numbers, $\sqrt{a} < \sqrt{b} \iff a < b$. Comparing **squared distance** `distSq = x * x + y * y` in `long long` is faster, avoids `<cmath>`, and has **zero floating-point precision bugs**!
2. **Don't sort all `n` points ($O(n \log n)$):** We only need the `k` points with the *smallest* `distSq`.

### Min-Heap vs. Max-Heap Decision Rule
- **Want `k` SMALLEST (closest) -> Use a MAX-Heap of size `k`!**
- Think of the Max-Heap as holding your "current `k` closest points," with the **farthest of those `k`** sitting at the root.
- Whenever a new point arrives and pushes `size > k`, `extractMax()` immediately evicts the **farthest** point!
- After scanning all `n` points, the `k` points still inside the heap are guaranteed to be the `k` closest.

### Step-by-Step Algorithm (Plain English)
1. Create an empty `MaxHeap` storing `PointItem { x, y, distSq }`, ordered by `distSq`.
2. For every point `(x, y)`:
   - Compute `distSq = (long long)x * x + (long long)y * y`.
   - Insert `{x, y, distSq}` into the `MaxHeap`.
   - If `heap.getSize() > k`, call `heap.extractMax()`.
3. Drain the remaining `k` points from the heap into the answer list.

### Key Invariants & Edge Cases
- **Overflow Prevention:** Coordinates can be up to $\pm 10^4$ (or larger in general); casting `x` and `y` to `long long` before multiplying prevents 32-bit overflow.
- **Equal distances:** Two different points can share the same `distSq` (e.g., `(1, 2)` and `(-2, 1)` both have `5`). The problem guarantees the answer is unique or any tie-order is accepted.

---

## 3. Detailed Step-by-Step Trace

Input: `points = [[3, 3], [5, -1], [-2, 4]]`, `k = 2`

| Step | Point `(x, y)` | `distSq = x^2 + y^2` | Action | Evicted? | Max-Heap (farthest -> closest) |
| :---: | :---: | :---: | :--- | :---: | :--- |
| 1 | `(3, 3)` | `9 + 9 = 18` | Insert (size 1 <= 2) | — | `(3,3): 18` |
| 2 | `(5, -1)` | `25 + 1 = 26` | Insert (size 2 <= 2) | — | `(5,-1): 26`, `(3,3): 18` |
| 3 | `(-2, 4)` | `4 + 16 = 20` | Insert (size 3 > 2) | Pop `(5,-1): 26` | `(-2,4): 20`, `(3,3): 18` |

Drain heap -> **`[[-2, 4], [3, 3]]`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(n \log k)$ — each of the `n` points does one insert and at most one extract on a heap of size at most `k + 1`.
- **Space Complexity:** $O(k)$ for the Max-Heap.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #1337 — The K Weakest Rows in a Matrix** (same Max-Heap of size `k` for `k` *smallest* items)
- **LC #215 — Kth Largest Element in an Array** (opposite direction: Min-Heap of size `k` for `k` *largest*)
- **LC #658 — Find K Closest Elements** (same distance-based Max-Heap of size `k`, or binary search on sorted input)

---

## 6. Implementations

- **Standard C++:** [03-k-closest-points-to-origin.cpp](03-k-closest-points-to-origin.cpp) — custom `MaxHeap` of `PointItem` structs.
- **Pure Raw-Array C++:** [03-k-closest-points-to-origin-array.cpp](03-k-closest-points-to-origin-array.cpp) — zero STL containers; passes parallel raw arrays `xs[], ys[]` and fills `PointItem out[]`.
