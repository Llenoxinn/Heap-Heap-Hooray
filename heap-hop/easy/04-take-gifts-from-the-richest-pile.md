# 04. Take Gifts From the Richest Pile (LeetCode #2558)

- **Difficulty:** Easy
- **Pattern:** Repeated Max-Heap Extract-Modify-Reinsert
- **Reference:** [LeetCode 2558 — Take Gifts From the Richest Pile](https://leetcode.com/problems/take-gifts-from-the-richest-pile/)

---

## 1. Problem Statement

You are given an integer array `gifts` where `gifts[i]` is the number of gifts in pile `i`, and an integer `k`. For `k` seconds, do the following:
1. Choose the pile with the **maximum** number of gifts.
2. Replace it with `floor(sqrt(gifts))` (leaving that many behind and taking the rest).

Return the **total number of gifts remaining** across all piles after `k` seconds.

---

## 2. How to Approach This Problem (Mental Model)

### Brute Force First (Why It's Too Slow)
Scanning the entire array each second to find the maximum pile takes $O(n)$ per second, or $O(k \cdot n)$ total. If `n = 1000` and `k = 1000`, that's a million comparisons; for larger `n, k`, it scales poorly.

### The "Aha!" Moment (Why Heap?)
Notice the exact trigger: **"Each step, pick the current maximum, shrink it, and put it back."**
- Because the modified pile shrinks (`sqrt(x) <= x`), a *different* pile may become the new maximum on the next second.
- A **Max-Heap** finds the maximum in $O(1)$ and updates the ordering after replacement in **$O(\log n)$**.

### Min-Heap vs. Max-Heap Decision Rule
- Every second targets the **richest (largest)** pile -> **Max-Heap**.

### Step-by-Step Algorithm (Plain English)
1. Insert all elements of `gifts` into a `MaxHeap`.
2. Repeat `k` times:
   - `richest = heap.extractMax()`
   - `heap.insert(intSqrt(richest))`
3. Sum all remaining values in the heap using a `long long` accumulator (to prevent 32-bit integer overflow) and return the sum.

### Key Invariants & Edge Cases
- **Overflow Trap:** Individual piles can be up to $10^9$ and there can be $10^3$ piles, so the sum can exceed `2,147,483,647` (`INT_MAX`). Always accumulate the sum in `long long`.
- **Precision Trap with `sqrt()`:** Floating-point `sqrt()` can occasionally suffer rounding quirks on huge integers. Writing a 10-line binary search `intSqrt(n)` (using `long long mid * mid <= n`) is 100% exact and avoids `<cmath>` altogether!
- **Pile of size `1`:** `floor(sqrt(1)) = 1`, so re-inserting `1` keeps the heap size and sum valid even if `k` is huge.

---

## 3. Detailed Step-by-Step Trace

Input: `gifts = [25, 64, 9, 4, 100]`, `k = 4`

Initial Max-Heap (sorted view): `[100, 64, 25, 9, 4]`

| Second | Extracted Max | `floor(sqrt(max))` | Heap After Re-Insert (sorted view) |
| :---: | :---: | :---: | :--- |
| 1 | `100` | `10` | `[64, 25, 10, 9, 4]` |
| 2 | `64` | `8` | `[25, 10, 9, 8, 4]` |
| 3 | `25` | `5` | `[10, 9, 8, 5, 4]` |
| 4 | `10` | `3` | `[9, 8, 5, 4, 3]` |

Drain heap and sum: `9 + 8 + 5 + 4 + 3 =` **`29`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O((n + k) \log n)$
  - `n` initial inserts: $O(n \log n)$.
  - `k` rounds of extract + insert: $O(k \log n)$ (plus $O(\log(\max \text{gift}))$ for binary-search `intSqrt`).
  - Draining `n` elements for the sum: $O(n \log n)$.
- **Space Complexity:** $O(n)$ for the Max-Heap.

---

## 5. Pattern Transfer (Related LeetCode Problems)

This **repeatedly extract max, shrink it, re-insert** pattern directly transfers to:
- **LC #1962 — Remove Stones to Minimize the Total** (exact same pattern with `x - floor(x / 2)`)
- **LC #2208 — Minimum Operations to Halve Array Sum** (Max-Heap of `double`s, halving the largest until sum drops by half)
- **LC #1046 — Last Stone Weight** (extract top 2 maxes and push back difference)

---

## 6. Implementations

- **Standard C++:** [04-take-gifts-from-the-richest-pile.cpp](04-take-gifts-from-the-richest-pile.cpp) — custom `MaxHeap` + exact binary-search `intSqrt`.
- **Pure Raw-Array C++:** [04-take-gifts-from-the-richest-pile-array.cpp](04-take-gifts-from-the-richest-pile-array.cpp) — zero STL containers; uses `int items[MAX]` and raw `int gifts[], int n`.
