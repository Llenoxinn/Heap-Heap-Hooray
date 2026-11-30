# 05. The K Weakest Rows in a Matrix (LeetCode #1337)

- **Difficulty:** Easy
- **Pattern:** Opposite-Heap Top-K + Custom Tie-Breaker
- **Reference:** [LeetCode 1337 — The K Weakest Rows in a Matrix](https://leetcode.com/problems/the-k-weakest-rows-in-a-matrix/)

---

## 1. Problem Statement

You are given an `m x n` binary matrix `mat` where every row has all `1`s (soldiers) on the left and all `0`s (civilians) on the right. Row `i` is **weaker** than row `j` if:
1. Row `i` has **fewer soldiers** than row `j`, OR
2. They have the **same number of soldiers** and `i < j`.

Return the indices of the `k` weakest rows ordered from **weakest to strongest**.

---

## 2. How to Approach This Problem (Mental Model)

### Two Sub-Problems to Spot Immediately
1. **Counting soldiers per row:** Because all `1`s come before `0`s, each row is sorted! Instead of scanning all `n` columns in $O(n)$, **binary search** for the first `0` in **$O(\log n)$**.
2. **Selecting the `k` weakest rows:** You don't need to sort all `m` rows in $O(m \log m)$ — you only need the `k` smallest `(soldiers, rowIdx)` pairs!

### Min-Heap vs. Max-Heap Decision Rule
- We want the **`k` weakest (smallest)** rows -> apply the **Opposite-Heap Rule**: use a **Max-Heap of size `k`**!
- Define `isStronger(a, b)`:
  - `a` is stronger than `b` if `a.soldiers > b.soldiers`, OR (`a.soldiers == b.soldiers` and `a.rowIdx > b.rowIdx`).
- That puts the **strongest** of our `k` candidates at the root. Whenever `heap.getSize() > k`, `extractMax()` kicks out the strongest row!
- **Bonus Trick for Output Order:** When we drain the final `k` elements from a **Max-Heap**, they come out from *strongest to weakest* — so fill `res[k - 1]` down to `res[0]` to get *weakest to strongest* with zero extra sorting!

### Step-by-Step Algorithm (Plain English)
1. For each row `i` from `0` to `m - 1`:
   - Binary search `mat[i]` to get `soldiers`.
   - Insert `{soldiers, i}` into the `MaxHeap` (ordered by `isStronger`).
   - If `heap.getSize() > k`, call `heap.extractMax()`.
2. Create `res` of length `k`.
3. For `idx = k - 1` down to `0`:
   - `res[idx] = heap.extractMax().rowIdx`.
4. Return `res`.

### Key Invariants & Edge Cases
- **All `1`s or all `0`s in a row:** Binary search with `lo = 0, hi = cols` returns `cols` (all `1`s) or `0` (all `0`s) cleanly.
- **Tie-breaker direction:** Be careful! A *larger* `rowIdx` is *stronger*, so on a tie the Max-Heap evicts the larger `rowIdx` first, keeping the smaller (weaker) `rowIdx`.

---

## 3. Detailed Step-by-Step Trace

Input: `k = 3`, rows have soldier counts:
- Row `0`: `2`, Row `1`: `4`, Row `2`: `1`, Row `3`: `2`, Row `4`: `5`.

| Step | Row `(soldiers, idx)` | Action | Evicted? | Max-Heap (strongest -> weakest) |
| :---: | :---: | :--- | :---: | :--- |
| 1 | `(2, 0)` | Insert (size 1 <= 3) | — | `(2, 0)` |
| 2 | `(4, 1)` | Insert (size 2 <= 3) | — | `(4, 1), (2, 0)` |
| 3 | `(1, 2)` | Insert (size 3 <= 3) | — | `(4, 1), (2, 0), (1, 2)` |
| 4 | `(2, 3)` | Insert (size 4 > 3) | Pop `(4, 1)` | `(2, 3), (2, 0), (1, 2)` |
| 5 | `(5, 4)` | Insert (size 4 > 3) | Pop `(5, 4)` | `(2, 3), (2, 0), (1, 2)` |

Drain into `res` from back (`i = 2`) to front (`i = 0`):
- Pop `(2, 3)` -> `res[2] = 3`
- Pop `(2, 0)` -> `res[1] = 0`
- Pop `(1, 2)` -> `res[0] = 2`

Final Output: **`[2, 0, 3]`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(m \log n + m \log k)$
  - Binary searching `m` rows of width `n`: $O(m \log n)$.
  - `m` heap insertions + up to `m - k` extractions on a heap of size `k + 1`: $O(m \log k)$.
- **Space Complexity:** $O(k)$ for the Max-Heap.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #973 — K Closest Points to Origin** (same Max-Heap of size `k` to keep the `k` *smallest* items)
- **LC #692 — Top K Frequent Words** (same custom tie-breaker pattern: frequency first, lexicographical order second)

---

## 6. Implementations

- **Standard C++:** [05-the-k-weakest-rows-in-a-matrix.cpp](05-the-k-weakest-rows-in-a-matrix.cpp) — custom `MaxHeap` with `isStronger` comparator and binary search.
- **Pure Raw-Array C++:** [05-the-k-weakest-rows-in-a-matrix-array.cpp](05-the-k-weakest-rows-in-a-matrix-array.cpp) — zero STL containers; operates on a raw 2D array `int mat[][5]`.
