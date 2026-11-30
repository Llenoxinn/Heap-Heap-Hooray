# 06. Kth Smallest Element in a Sorted Matrix (LeetCode #378)

- **Difficulty:** Medium
- **Pattern:** 2D K-Way Merge Min-Heap
- **Reference:** [LeetCode 378 — Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)

---

## 1. Problem Statement

Given an `n x n` matrix where **every row** and **every column** is sorted in non-decreasing order, return the **`k`-th smallest** element in the matrix.

**Example:**
```text
matrix = [
  [ 1,  5,  9],
  [10, 11, 13],
  [12, 13, 15]
], k = 8
```
Sorted order: `[1, 5, 9, 10, 11, 12, 13, 13, 15]` -> 8th smallest is **`13`**.

---

## 2. How to Approach This Problem (Mental Model)

### Brute Force First (Why It Wastes the Sorted Property)
Flattening all $n^2$ elements and sorting takes $O(n^2 \log n)$ and completely ignores the fact that every row is *already sorted*!

### The "Aha!" Moment (See Each Row as a Sorted List!)
Reframe the 2D matrix as **`n` sorted lists stacked on top of each other**!
- Finding the `k`-th smallest element across `n` sorted lists is literally **K-Way Merge (LC #23)** stopped after `k` pops!
- Even better: the `k`-th smallest element can never come from row `k` or below (because rows `0 .. k-1` already have their first elements $\le$ row `k`'s first element, since column 0 is also sorted!). So we only need to seed the first **`min(n, k)` rows**!

### Min-Heap vs. Max-Heap Decision Rule
- We want to pop elements in **ascending order** (1st smallest, 2nd smallest, ..., `k`-th smallest) -> **Min-Heap** storing `Cell { val, row, col }`.
- When we pop `(val, r, c)`, the next candidate from row `r` is `(matrix[r][c + 1], r, c + 1)`.

### Step-by-Step Algorithm (Plain English)
1. Let `rowsToSeed = min(n, k)`.
2. Insert `{matrix[r][0], r, 0}` into a `MinHeap` for `r = 0 .. rowsToSeed - 1`.
3. Repeat `k` times:
   - `cur = heap.extractMin()`
   - `ans = cur.val`
   - If `cur.col + 1 < n`, insert `{matrix[cur.row][cur.col + 1], cur.row, cur.col + 1}`.
4. Return `ans`.

### Key Invariants & Edge Cases
- **No duplicates in heap:** Because each row only ever advances rightward (`col + 1`), every cell `(r, c)` is pushed at most once — no `visited` matrix is needed!
- **`k = 1`:** Only row `0` is seeded; returns `matrix[0][0]` in $O(1)$.
- **Duplicate values in matrix:** Handled naturally because each cell is tracked by `(row, col)`.

---

## 3. Detailed Step-by-Step Trace

Input: `matrix = [[1, 5, 9], [10, 11, 13], [12, 13, 15]]`, `k = 8`

Initial Min-Heap frontier: `(1, r0, c0)`, `(10, r1, c0)`, `(12, r2, c0)`

| Pop # | Extracted `(val, r, c)` | Push Next in Same Row | Min-Heap Frontier After Step |
| :---: | :---: | :---: | :--- |
| 1 | `(1, 0, 0)` | `(5, 0, 1)` | `5, 10, 12` |
| 2 | `(5, 0, 1)` | `(9, 0, 2)` | `9, 10, 12` |
| 3 | `(9, 0, 2)` | *(row 0 done)* | `10, 12` |
| 4 | `(10, 1, 0)` | `(11, 1, 1)` | `11, 12` |
| 5 | `(11, 1, 1)` | `(13, 1, 2)` | `12, 13` |
| 6 | `(12, 2, 0)` | `(13, 2, 1)` | `13, 13` |
| 7 | `(13, 1, 2)` | *(row 1 done)* | `13` |
| 8 | **`(13, 2, 1)`** | `(15, 2, 2)` | `15` |

8th popped value is **`13`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O((m + k) \log m)$ where $m = \min(n, k)$ — seeding `m` rows + `k` pops/pushes on a heap of size at most `m`.
- **Space Complexity:** $O(\min(n, k))$ — the heap holds at most 1 active cell per row.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #23 — Merge k Sorted Lists** (the exact same K-way merge Min-Heap frontier)
- **LC #373 — Find K Pairs with Smallest Sums** (an *implicit* sorted matrix where `matrix[i][j] = nums1[i] + nums2[j]`!)
- **LC #632 — Smallest Range Covering Elements from K Lists** (same K-way Min-Heap + tracking `currMax`)

---

## 6. Implementations

- **Standard C++:** [06-kth-smallest-element-in-a-sorted-matrix.cpp](06-kth-smallest-element-in-a-sorted-matrix.cpp) — custom `MinHeap` of `Cell { val, row, col }`.
- **Pure Raw-Array C++:** [06-kth-smallest-element-in-a-sorted-matrix-array.cpp](06-kth-smallest-element-in-a-sorted-matrix-array.cpp) — zero STL containers; operates directly on `int matrix[][3]`.
