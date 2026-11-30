# 06. Minimum Amount of Time to Fill Cups (LeetCode #2335)

- **Difficulty:** Easy
- **Pattern:** Greedy Max-Heap Pair Reduction
- **Reference:** [LeetCode 2335 — Minimum Amount of Time to Fill Cups](https://leetcode.com/problems/minimum-amount-of-time-to-fill-cups/)

---

## 1. Problem Statement

A water dispenser serves cold, warm, and hot water. Every second, you can either:
- Fill **2 cups** of **different** water types, OR
- Fill **1 cup** of any water type.

Given `amount = [cold, warm, hot]`, return the **minimum number of seconds** required to fill all cups.

---

## 2. How to Approach This Problem (Mental Model)

### Why Greedy Choice Matters
Suppose `amount = [5, 4, 4]`.
- **Bad greedy (pair the two smallest):** Pairing `4` and `4` four times leaves `[5, 0, 0]`, forcing 5 solo seconds -> `4 + 5 = 9` seconds!
- **Good greedy (pair the two largest):** Always reduce the **two largest** remaining demands together! That keeps the counts balanced so you maximize how many seconds fill 2 cups at once -> only `7` seconds!

### The "Aha!" Moment (Why Heap?)
Each second we want to:
1. Grab the **two largest** positive counts.
2. Decrement both by `1`.
3. Put any count still `> 0` back into the pool.

That is the textbook **Max-Heap greedy simulation** (and generalizes cleanly even if there were `k` water types instead of 3!).

### Min-Heap vs. Max-Heap Decision Rule
- We always want to pair the **two highest** remaining counts -> **Max-Heap**.

### Step-by-Step Algorithm (Plain English)
1. Push every value `> 0` from `amount` into a `MaxHeap`.
2. Set `seconds = 0`.
3. While `!heap.isEmpty()`:
   - Pop `first = heap.extractMax() - 1`.
   - If `!heap.isEmpty()`, pop `second = heap.extractMax() - 1`; otherwise `second = 0`.
   - If `first > 0`, re-insert `first`.
   - If `second > 0`, re-insert `second`.
   - Increment `seconds`.
4. Return `seconds`.

### Key Invariants & Edge Cases
- **All zeros (`[0, 0, 0]`):** Nothing is pushed into the heap; loop doesn't run -> returns `0`.
- **One dominant type (`[5, 0, 0]`):** Only `5` enters the heap; `second` stays `0` each turn -> returns `5`.
- **Math cross-check:** Notice the theoretical lower bound is `max(maxVal, ceil(sum / 2))`. For `[5, 4, 4]`, `max(5, ceil(13/2)) = max(5, 7) = 7` — the Max-Heap simulation always achieves this exact optimum!

---

## 3. Detailed Step-by-Step Trace

Input: `amount = [5, 4, 4]`

| Second | Pop `first` | Pop `second` | Push Back (`> 0`) | Max-Heap After Step |
| :---: | :---: | :---: | :--- | :--- |
| 1 | `5` (-> `4`) | `4` (-> `3`) | `4, 3` | `[4, 4, 3]` |
| 2 | `4` (-> `3`) | `4` (-> `3`) | `3, 3` | `[3, 3, 3]` |
| 3 | `3` (-> `2`) | `3` (-> `2`) | `2, 2` | `[3, 2, 2]` |
| 4 | `3` (-> `2`) | `2` (-> `1`) | `2, 1` | `[2, 2, 1]` |
| 5 | `2` (-> `1`) | `2` (-> `1`) | `1, 1` | `[1, 1, 1]` |
| 6 | `1` (-> `0`) | `1` (-> `0`) | *(none)* | `[1]` |
| 7 | `1` (-> `0`) | *(empty)* | *(none)* | `[]` |

Heap is empty -> return **`7`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(S \log 3) = O(S)$ where $S = \text{sum}(\text{amount})$ (at most $S$ iterations, each doing $O(\log 3) = O(1)$ heap work).
- **Space Complexity:** $O(1)$ — heap never holds more than 3 elements.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #1753 — Maximum Score From Removing Stones** (almost identical: decrement two largest piles until `< 2` piles remain)
- **LC #1046 — Last Stone Weight** (extract top 2 maxes and re-insert difference)
- **LC #767 — Reorganize String** (always pick most-frequent available item to avoid getting stuck with leftovers at the end)

---

## 6. Implementations

- **Standard C++:** [06-minimum-amount-of-time-to-fill-cups.cpp](06-minimum-amount-of-time-to-fill-cups.cpp) — custom `MaxHeap` backed by `std::vector`.
- **Pure Raw-Array C++:** [06-minimum-amount-of-time-to-fill-cups-array.cpp](06-minimum-amount-of-time-to-fill-cups-array.cpp) — zero STL containers; uses `int items[MAX]` and raw `int amount[], int n`.
