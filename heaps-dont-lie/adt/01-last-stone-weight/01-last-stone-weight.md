# 01. Last Stone Weight — Black-Box ADT (LC #1046)

- **LeetCode Problem:** LC #1046
- **Difficulty:** Easy
- **Pattern:** Greedy Max-Heap Simulation (Black-Box ADT)
- **ADT Header:** [`heap_adt.hpp`](../heap_adt.hpp)
- **Reference:** [LeetCode 1046 — Last Stone Weight](https://leetcode.com/problems/last-stone-weight/)

---

## Problem Statement

You are given an array of positive integers `stones`. On each turn, pick the **two heaviest stones** (`x <= y`) and smash them:
- If `x == y`, both are destroyed.
- If `x != y`, the heavier stone survives with weight `y - x`.

Return the weight of the last remaining stone, or `0` if none remain.

### Examples

- `stones = [2, 7, 4, 1, 8, 1]` -> `1`
- `stones = [1]` -> `1`

---

## Black-Box ADT Contract Used

`lastStoneWeight<MaxHeapADT>` interacts with `MaxHeapADT` strictly through the public contract defined in [`heap_adt.hpp`](../heap_adt.hpp):

| Method | Purpose in Solution | Complexity (`BinaryHeap`) | Complexity (`DaryHeap`, $d=4$) |
| :--- | :--- | :---: | :---: |
| `push(int val)` | Insert initial weights and `y - x` survivors | $O(\log_2 n)$ | $O(\log_4 n)$ |
| `pop()` | Extract heaviest (`y`) and second-heaviest (`x`) stones | $O(\log_2 n)$ | $O(4 \log_4 n)$ |
| `getSize()` | Continue loop while `getSize() > 1` | $O(1)$ | $O(1)$ |
| `isEmpty()` | Check if zero stones remain at termination | $O(1)$ | $O(1)$ |

Zero internal fields (`items[]`, `size`, `arity`) are touched anywhere in the algorithm.

---

## Step-by-Step Thinking Process

1. **Spot the Trigger:** Repeatedly removing the top 2 maximums and inserting a new difference requires a Max-Heap interface (`MaxHeapADT`).
2. **Design:** Parameterize `lastStoneWeight<MaxHeapADT>(stones)` over the heap type itself so `BinaryMaxHeap<int>` and `DaryMaxHeap<int>` are drop-in interchangeable.
3. **Algorithm Blueprint:**
   - Push every `stones[i]` into `MaxHeapADT heap`.
   - While `heap.getSize() > 1`, pop `y` then `x`; if `y != x`, `heap.push(y - x)`.
   - Return `heap.isEmpty() ? 0 : heap.pop()`.

---

## Step-by-Step Dry-Run Trace

Input: `stones = [2, 7, 4, 1, 8, 1]`

| Round | `pop()` #1 (`y`) | `pop()` #2 (`x`) | `y - x` | `push(y - x)`? | `getSize()` After |
| :---: | :---: | :---: | :---: | :---: | :---: |
| 1 | `8` | `7` | `1` | Yes (`1`) | `5` |
| 2 | `4` | `2` | `2` | Yes (`2`) | `4` |
| 3 | `2` | `1` | `1` | Yes (`1`) | `3` |
| 4 | `1` | `1` | `0` | No | `1` |

Loop exits (`getSize() == 1`); final `pop()` returns **`1`**.

---

## `BinaryHeap` (2-ary) vs. `DaryHeap` (4-ary) Trade-Offs

| Metric | `BinaryMaxHeap<int>` (1-indexed, $d=2$) | `DaryMaxHeap<int>` (0-indexed, $d=4$) |
| :--- | :--- | :--- |
| **Tree Height** | $\approx \log_2 n$ | $\approx \log_4 n = \frac{1}{2} \log_2 n$ (twice as shallow) |
| **`push` Comparisons** | Up to $\log_2 n$ | Up to $\frac{1}{2} \log_2 n$ (2x fewer parent swaps) |
| **`pop` Comparisons** | $\approx 2 \log_2 n$ | $\approx 4 \log_4 n = 2 \log_2 n$ (with contiguous 4-child scans) |
| **Best Fit Here** | Balanced push/pop ratio when `n` is small | Better L1 cache locality per node on large stone counts |

---

## Edge Cases

- **Single stone (`[1]`):** `getSize() > 1` does not run -> `pop()` returns `1`.
- **All stones annihilate (`[5, 5]`):** `isEmpty()` returns `true` -> returns `0`.
- **Empty input (`[]`):** `isEmpty()` is `true` -> returns `0`.

---

## Implementation

- **Black-Box ADT C++:** [01-last-stone-weight.cpp](01-last-stone-weight.cpp) — runs every test on both `BinaryMaxHeap<int>` and `DaryMaxHeap<int>`.
