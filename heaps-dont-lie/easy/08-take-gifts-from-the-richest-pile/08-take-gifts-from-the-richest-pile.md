# 08. Take Gifts From the Richest Pile (LC #2558)

- **LeetCode Problem:** LC #2558
- **Difficulty:** Easy
- **Pattern:** Max-Heap Extract-Modify-Reinsert / Floyd $O(n)$ Build + In-Place `replaceMax`
- **Reference:** [LeetCode 2558 — Take Gifts From the Richest Pile](https://leetcode.com/problems/take-gifts-from-the-richest-pile/)

---

## Problem Statement

You are given an integer array `gifts` denoting the number of gifts in various piles. Every second, you do the following:
- Choose the pile with the **maximum** number of gifts.
- If there is more than one pile with the maximum number of gifts, choose any.
- Leave behind the **floor of the square root** of the number of gifts in that pile, and take the rest of the gifts.

Return the number of gifts remaining after `k` seconds.

### Examples

- **Example 1:** `gifts = [25, 64, 9, 4, 100]`, `k = 4` -> Output: `29`
  - Second 1: `100` -> `floor(sqrt(100)) = 10` -> `[25, 64, 9, 4, 10]`
  - Second 2: `64` -> `8` -> `[25, 8, 9, 4, 10]`
  - Second 3: `25` -> `5` -> `[5, 8, 9, 4, 10]`
  - Second 4: `10` -> `3` -> `[5, 8, 9, 4, 3]`
  - Total remaining = `5 + 8 + 9 + 4 + 3 = 29`.
- **Example 2:** `gifts = [1, 1, 1, 1]`, `k = 4` -> Output: `4`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrases: *"choose the pile with the maximum"*, *"leave behind `floor(sqrt(x))`"*, *"repeat `k` seconds"*.
- Repeatedly picking the current maximum and replacing it with a smaller modified value is a textbook **Max-Heap** loop.

### 2. Brute Force Bottleneck
- Scanning the array for the maximum in each of the `k` seconds takes $O(n \cdot k)$ time.
- Re-sorting every second takes $O(k \cdot n \log n)$ time.

### 3. Data Structure Design
- **Standard Heap Approach:** Insert all `n` piles one by one ($O(n \log n)$), then run `k` iterations of `extractMax()` + `insert(floorSqrt(top))` (two $O(\log n)$ percolations per second).
- **Optimal Floyd + `replaceMax` Heap Approach:**
  1. Copy/use the array inside a 1-indexed array and run **Floyd's bottom-up `buildHeap()`** from `size / 2` down to `1` in **$O(n)$** time!
  2. Replace the root in-place with **`replaceMax(floorSqrt(getMax()))`**, which overwrites `items[1]` and executes a **single** top-down `maxHeapify(1)` instead of a pop + push!
  3. **Early-exit optimization:** If `getMax() <= 1`, then `floor(sqrt(1)) == 1`, so no future step can change any pile — `break` immediately!

### 4. Algorithm Blueprint

#### Approach A: Incremental `MaxHeap` (`extractMax` + `insert`)
1. Insert each `gifts[i]` into a 1-indexed `MaxHeap`.
2. Repeat `k` times:
   - `top = heap.extractMax()`
   - `heap.insert(floorSqrt(top))`
3. Sum all remaining elements as `long long` (`int` overflows when piles reach $10^9$!).

#### Approach B: Floyd $O(n)$ Build + In-Place `replaceMax` + Early Exit (Fastest Optimal)
1. Initialize the heap buffer in 1-indexed positions `1..n` and call `buildHeap()` ($O(n)$).
2. Loop `sec = 0 .. k - 1`:
   - If `heap.getMax() <= 1`, `break` early.
   - `heap.replaceMax(floorSqrt(heap.getMax()))` (one `maxHeapify(1)` call).
3. Sum remaining elements using `long long`.

*(Bonus safety note: `floorSqrt(x)` uses integer binary search `mid <= x / mid` instead of floating-point `std::sqrt`, guaranteeing zero rounding bugs for huge integers.)*

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | Incremental `MaxHeap` (`extract` + `insert`) | Floyd $O(n)$ Build + In-Place `replaceMax` |
| :--- | :--- | :--- |
| **Build Time** | $O(n \log n)$ | **$O(n)$** |
| **Per-Second Work** | `extractMax()` + `insert()` (2 passes) | **`replaceMax()` (1 `maxHeapify(1)` pass) + early `<= 1` exit** |
| **Total Time** | $O((n + k) \log n)$ | **$O(n + k \log n)$** |
| **Space Complexity** | $O(n)$ | $O(n)$ (or **$O(1)$** extra if mutating input in place) |

---

## Step-by-Step Dry-Run Trace

Input: `gifts = [25, 64, 9, 4, 100]`, `k = 4`

### Floyd Build + `replaceMax` Trace
1. **Floyd `buildHeap` on `[_, 25, 64, 9, 4, 100]`:**
   - `i = 2`: `maxHeapify(2)` swaps `64` and `100` -> `[_, 25, 100, 9, 4, 64]`
   - `i = 1`: `maxHeapify(1)` swaps `25` and `100`, then `25` and `64` -> `[_, 100, 64, 9, 4, 25]`

| Second | `getMax()` | `floorSqrt(top)` | Heap Array (`1..5`) After `replaceMax` |
| :---: | :---: | :---: | :--- |
| 1 | `100` | `10` | `[64, 25, 9, 4, 10]` |
| 2 | `64` | `8` | `[25, 10, 9, 4, 8]` |
| 3 | `25` | `5` | `[10, 8, 9, 4, 5]` |
| 4 | `10` | `3` | `[9, 8, 3, 4, 5]` |

Final Sum: `9 + 8 + 3 + 4 + 5 =` **`29`**.

---

## Edge Cases & Common Pitfalls

- **32-bit `int` sum overflow:** `gifts[i]` can be up to $10^9$ and `n` up to $10^3$, so the total can reach $10^{12}$. Always accumulate the sum in `long long`.
- **`floor(sqrt(x))` precision:** Integer binary search with `mid <= x / mid` avoids `double` conversion issues for large values.
- **`k = 0` or empty array:** Loop runs 0 times; sums original elements (or `0`).
- **All piles equal `1`:** Early break avoids wasting $O(k \log n)$ work when `k` is huge.

---

## Implementations & Comparison

- **Standard C++:** [08-take-gifts-from-the-richest-pile.cpp](08-take-gifts-from-the-richest-pile.cpp) — Incremental `MaxHeap` vs. Floyd $O(n)$ Build + `replaceMax`.
- **Pure Raw-Array C++:** [08-take-gifts-from-the-richest-pile-array.cpp](08-take-gifts-from-the-richest-pile-array.cpp) — fixed-size `long long items[MAX]`, zero STL containers.

---

## Time & Space Complexity

- **Time Complexity:**
  - Incremental `MaxHeap`: $O((n + k) \log n)$.
  - Floyd `buildHeap` + `replaceMax`: **$O(n + k \log n)$** (nearly twice as fast per iteration and linear build time).
- **Space Complexity:** $O(n)$ for the heap array (or $O(1)$ extra space if building in place on an already 1-indexed mutable array).
