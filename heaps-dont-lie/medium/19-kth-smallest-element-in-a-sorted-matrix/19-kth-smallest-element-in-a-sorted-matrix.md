# 19. Kth Smallest Element in a Sorted Matrix (LC #378)

- **LeetCode Problem:** LC #378
- **Difficulty:** Medium
- **Pattern:** 2D K-Way Merge Min-Heap / Value-Space Binary Search + Staircase Count
- **Reference:** [LeetCode 378 — Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)

---

## Problem Statement

Given an `n x n` matrix where each of the rows and columns is sorted in **ascending order**, return the `k`-th smallest element in the matrix.

Note that it is the `k`-th smallest element in the **sorted order**, not the `k`-th distinct element.

### Examples

- **Example 1:**
  ```text
  matrix = [
    [ 1,  5,  9],
    [10, 11, 13],
    [12, 13, 15]
  ], k = 8
  ```
  Sorted elements: `[1, 5, 9, 10, 11, 12, 13, 13, 15]` -> `8`-th smallest is `13`.

- **Example 2:** `matrix = [[-5]], k = 1` -> Output: `-5`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrases: *"rows and columns sorted in ascending order"*, *"K-th smallest element"*.
- Each row is already a sorted list! Finding the `k`-th smallest across `n` sorted rows is an exact **K-Way Merge** using a **Min-Heap**.
- Furthermore, when space must be $O(1)$, monotonic row+column ordering enables a **Value-Space Binary Search** over `[mat[0][0], mat[n-1][n-1]]`.

### 2. Brute Force Bottleneck
- Flattening all $n^2$ elements and sorting takes $O(n^2 \log n)$ time and $O(n^2)$ space—completely ignoring the sorted row/column structure.

### 3. Data Structure Design
- **Custom `MinHeap` of `Cell{int val; int r; int c;}`:**
  - Seed only column `0` of the first `min(n, k)` rows.
  - Because `matrix[r][c] <= matrix[r][c + 1]`, we only enqueue `(r, c + 1)` right after `(r, c)` is popped.
- **Value-Space Binary Search + Bottom-Left Staircase ($O(1)$ Space Optimal):**
  - Let `lo = mat[0][0]`, `hi = mat[n-1][n-1]`.
  - For a guess `mid`, count how many elements in the matrix are `<= mid` in **$O(n)$ time** by starting at the **bottom-left corner** `(r = n - 1, c = 0)`:
    - If `mat[r][c] <= mid`: every cell above it in column `c` (`0..r`) is also `<= mid`, so add `r + 1` to `count` and step right (`c++`).
    - Else (`mat[r][c] > mid`): step up (`r--`).
  - If `count < k`, the `k`-th smallest must be `> mid` (`lo = mid + 1`); otherwise `hi = mid`.

### 4. Algorithm Blueprint

#### Approach A: 2D K-Way Merge Min-Heap
1. Let `limit = min(n, k)`. Push `{matrix[r][0], r, 0}` for `r = 0 .. limit - 1` into `MinHeap`.
2. Repeat `k - 1` times:
   - Pop `{val, r, c} = heap.extractMin()`.
   - If `c + 1 < n`, push `{matrix[r][c + 1], r, c + 1}`.
3. Return `heap.extractMin().val`.

#### Approach B: Value-Space Binary Search + Staircase Count (Fastest $O(1)$ Space Optimal)
1. Use `long long lo = matrix[0][0]`, `hi = matrix[n - 1][n - 1]`.
2. While `lo < hi`:
   - `long long mid = lo + (hi - lo) / 2`.
   - Compute `cnt = countLessEqual(matrix, n, mid)` via bottom-left staircase in $O(n)$.
   - If `cnt < k`, `lo = mid + 1`; else `hi = mid`.
3. Return `(int)lo`.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | 2D K-Way Merge `MinHeap` | Value-Space Binary Search + Staircase |
| :--- | :--- | :--- |
| **Time Complexity** | $O(k \log(\min(n, k)))$ | **$O(n \log(V_{\max} - V_{\min}))$** |
| **Space Complexity** | $O(\min(n, k))$ | **$O(1)$** |
| **When Best** | Small $k$ (e.g., $k \ll n^2$) or arbitrary non-numeric keys | Large $k$ (e.g., $k \approx n^2 / 2$) or strict $O(1)$ memory |
| **Key Trade-Off** | Output-sensitive in $k$; works on any comparable values | $O(1)$ space & faster when $n \log R < n^2 \log n$ |

---

## Step-by-Step Dry-Run Trace

Input: `matrix = [[1, 5, 9], [10, 11, 13], [12, 13, 15]]`, `k = 8`

### Value-Space Binary Search Trace
| Iter | `lo` | `hi` | `mid` | `countLessEqual(mid)` | Decision |
| :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | `1` | `15` | `8` | `2` (`1, 5`) | `2 < 8` -> `lo = 9` |
| 2 | `9` | `15` | `12` | `6` (`1, 5, 9, 10, 11, 12`) | `6 < 8` -> `lo = 13` |
| 3 | `13` | `15` | `14` | `8` (`..., 13, 13`) | `8 >= 8` -> `hi = 14` |
| 4 | `13` | `14` | `13` | `8` (`..., 13, 13`) | `8 >= 8` -> `hi = 13` |

`lo == hi == 13` -> Return **`13`**.

*(Notice why binary search doesn't land on a number absent from the matrix: `lo` always converges to the smallest value `v` such that `countLessEqual(v) >= k`, which is guaranteed to actually exist in the matrix!)*

---

## Edge Cases & Common Pitfalls

- **Integer overflow & negative midpoint rounding:** If `lo = -2e9` and `hi = 2e9`, `hi - lo` overflows 32-bit `int`! Using `long long` for `lo`, `hi`, and `mid = lo + (hi - lo) / 2` guarantees `hi - lo >= 0`, so `mid` always rounds down cleanly even when both bounds are negative.
- **Duplicate values (`[12, 13, 15]` and `[10, 11, 13]`):** Checking `count <= k` vs `count < k` — ALWAYS test `if (cnt < k) lo = mid + 1; else hi = mid;` so duplicates don't cause early exit before finding the exact `k`-th smallest value.
- **`k > n`:** Seed at most `min(n, k)` rows in the heap (no need to push rows beyond `k`).

---

## Implementations & Comparison

- **Standard C++:** [19-kth-smallest-element-in-a-sorted-matrix.cpp](19-kth-smallest-element-in-a-sorted-matrix.cpp) — 2D K-Way Merge `MinHeap` vs. Value-Space Binary Search + Staircase.
- **Pure Raw-Array C++:** [19-kth-smallest-element-in-a-sorted-matrix-array.cpp](19-kth-smallest-element-in-a-sorted-matrix-array.cpp) — 2D raw array `int mat[MAXN][MAXN]`, zero STL containers.

---

## Time & Space Complexity

- **2D K-Way Merge `MinHeap`:** $O(\min(n, k) + k \log(\min(n, k)))$ time, $O(\min(n, k))$ space.
- **Value-Space Binary Search:** $O(n \log(\text{max} - \text{min}))$ time, $O(1)$ space.
