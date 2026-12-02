# 09. The K Weakest Rows in a Matrix (LC #1337)

- **LeetCode Problem:** LC #1337
- **Difficulty:** Easy
- **Pattern:** Binary Search + Bounded Max-Heap of Size $K$ / $O(1)$-Space Vertical Sweep
- **Reference:** [LeetCode 1337 — The K Weakest Rows in a Matrix](https://leetcode.com/problems/the-k-weakest-rows-in-a-matrix/)

---

## Problem Statement

You are given an `m x n` binary matrix `mat` of `1`'s (representing soldiers) and `0`'s (representing civilians). The soldiers are positioned **in front of** the civilians—that is, all the `1`'s will appear to the **left** of all the `0`'s in each row.

A row `i` is **weaker** than a row `j` if one of the following is true:
- The number of soldiers in row `i` is less than the number of soldiers in row `j`.
- Both rows have the same number of soldiers and `i < j`.

Return the indices of the `k` **weakest** rows in the matrix ordered from weakest to strongest.

### Examples

- **Example 1:**
  ```text
  mat = [
    [1,1,0,0,0],  // row 0 -> 2 soldiers
    [1,1,1,1,0],  // row 1 -> 4 soldiers
    [1,0,0,0,0],  // row 2 -> 1 soldier
    [1,1,0,0,0],  // row 3 -> 2 soldiers
    [1,1,1,1,1]   // row 4 -> 5 soldiers
  ], k = 3
  ```
  Output: `[2, 0, 3]`

- **Example 2:**
  ```text
  mat = [
    [1,0,0,0],  // row 0 -> 1
    [1,1,1,1],  // row 1 -> 4
    [1,0,0,0],  // row 2 -> 1
    [1,0,0,0]   // row 3 -> 1
  ], k = 2
  ```
  Output: `[0, 2]`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrases: *"K weakest rows"*, *"tie-breaker on smaller index"*, *"sorted rows of 1s then 0s"*.
- Asking for the **$K$ smallest** elements by a compound key `(soldiers, rowIdx)` is an immediate trigger for:
  1. **Binary Search** per row (since `1`s precede `0`s) to count soldiers in $O(\log n)$, plus
  2. **Bounded Max-Heap of size $k$** to evict the *strongest* candidate whenever the heap exceeds size $k$.

### 2. Brute Force Bottleneck
- Counting soldiers linearly per row takes $O(m \cdot n)$, and sorting all `m` rows takes $O(m \log m)$ with $O(m)$ space.

### 3. Data Structure Design
- **Custom Bounded `MaxHeap` of `RowInfo{int soldiers; int idx;}`:**
  - Define `isStronger(RowInfo a, RowInfo b)`: `a.soldiers > b.soldiers || (a.soldiers == b.soldiers && a.idx > b.idx)`.
  - Keeping the **strongest** of our `k` weakest candidates at `items[1]` lets us maintain only $k$ elements at any moment.
- **$O(1)$-Space Column-First Vertical Sweep:**
  - Notice that a row with exactly `c` soldiers transitions from `1` to `0` at column `c` (`mat[r][c] == 0 && (c == 0 || mat[r][c - 1] == 1)`).
  - Sweeping columns `c = 0 .. n - 1` from left to right and rows `r = 0 .. m - 1` from top to bottom discovers rows in exact increasing `(soldiers, idx)` order with **zero extra memory** (not even a `visited[]` array)!
  - Any all-`1` rows (`mat[r][n - 1] == 1`) are collected in a final row scan if fewer than `k` rows have been emitted.

### 4. Algorithm Blueprint

#### Approach A: Binary Search + Bounded Max-Heap of Size `k`
1. For each row `r = 0 .. m - 1`:
   - Binary search `firstZero` in `[0, n - 1]` -> `soldiers = firstZero`.
   - Insert `{soldiers, r}` into `MaxHeap`.
   - If `heap.getSize() > k`, `heap.extractMax()` (evicts the strongest row).
2. Pop all `k` elements from `MaxHeap` (strongest-to-weakest) into `result`, then reverse `result`.

#### Approach B: Column-First Vertical Sweep ($O(1)$ Auxiliary Space)
1. For `c = 0 .. n - 1`:
   - For `r = 0 .. m - 1`:
     - If `mat[r][c] == 0 && (c == 0 || mat[r][c - 1] == 1)`:
       - Append `r` to `result`; if `result.size() == k`, return `result`.
2. For `r = 0 .. m - 1`:
   - If `mat[r][n - 1] == 1`:
     - Append `r` to `result`; if `result.size() == k`, return `result`.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | Binary Search + Bounded `MaxHeap` | Column-First Vertical Sweep |
| :--- | :--- | :--- |
| **Time Complexity** | **$O(m \log n + m \log k)$** | $O(m \cdot n)$ worst case (often faster early exit when `k` is small & rows are weak) |
| **Extra Space** | $O(k)$ | **$O(1)$** (no heap, no `visited[]` array) |
| **When Best** | Very wide rows (`n` huge, `m` moderate) | Strict $O(1)$ space constraint or very sparse `1`s |
| **Key Trade-Off** | Uses binary search to avoid reading all `n` columns | Zero auxiliary space and zero sorting/heap overhead |

---

## Step-by-Step Dry-Run Trace

Input: `mat` from Example 1 (`k = 3`), counts `[2, 4, 1, 2, 5]`.

### Bounded Max-Heap Trace (`k = 3`)
| Row `r` | `soldiers` (Binary Search) | Action | Max-Heap `(soldiers, idx)` (Root = Strongest) |
| :---: | :---: | :--- | :--- |
| `0` | `2` | Insert `(2, 0)` | `[(2, 0)]` |
| `1` | `4` | Insert `(4, 1)` | `[(4, 1), (2, 0)]` |
| `2` | `1` | Insert `(1, 2)` (`size == 3`) | `[(4, 1), (2, 0), (1, 2)]` |
| `3` | `2` | Insert `(2, 3)`, `size > 3` -> pop `(4, 1)` | `[(2, 3), (2, 0), (1, 2)]` |
| `4` | `5` | Insert `(5, 4)`, `size > 3` -> pop `(5, 4)` | `[(2, 3), (2, 0), (1, 2)]` |

Drain `MaxHeap`: `(2, 3), (2, 0), (1, 2)` -> Reverse -> **`[2, 0, 3]`**.

---

## Edge Cases & Common Pitfalls

- **Tie-breaker direction in Max-Heap:** When two rows have equal soldiers, the row with the **larger** index is *stronger* and must sit closer to the root so it gets evicted first!
- **All-ones rows in Vertical Sweep:** Rows with zero `0`s never trigger `mat[r][c] == 0`, so the final `mat[r][n - 1] == 1` pass is essential.
- **All-zeros rows (`c == 0`):** Guard `c == 0 || mat[r][c - 1] == 1` carefully so column `0` doesn't access `c - 1 = -1`.

---

## Implementations & Comparison

- **Standard C++:** [09-the-k-weakest-rows-in-a-matrix.cpp](09-the-k-weakest-rows-in-a-matrix.cpp) — Binary Search + Bounded `MaxHeap` vs. $O(1)$-Space Vertical Sweep.
- **Pure Raw-Array C++:** [09-the-k-weakest-rows-in-a-matrix-array.cpp](09-the-k-weakest-rows-in-a-matrix-array.cpp) — 2D raw arrays (`int mat[MAXR][MAXC]`), zero STL containers.

---

## Time & Space Complexity

- **Binary Search + Bounded `MaxHeap`:** $O(m (\log n + \log k))$ time, $O(k)$ space.
- **Vertical Sweep:** $O(m \cdot n)$ worst-case time, $O(1)$ auxiliary space.
