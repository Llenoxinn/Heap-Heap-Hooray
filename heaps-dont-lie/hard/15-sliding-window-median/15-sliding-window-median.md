# 15. Sliding Window Median (LC #480)

- **LeetCode Problem:** LC #480
- **Difficulty:** Hard
- **Pattern:** Two Heaps + Lazy Deletion (`LazyMap`) / Sorted Window Binary Search
- **Reference:** [LeetCode 480 — Sliding Window Median](https://leetcode.com/problems/sliding-window-median/)

---

## Problem Statement

The **median** is the middle value in an ordered integer list. If the size of the list is even, there is no middle value, so the median is the mean of the two middle values.

You are given an integer array `nums` and an integer `k`. There is a sliding window of size `k` which is moving from the very left of the array to the very right. You can only see the `k` numbers in the window. Each time the sliding window moves right by one position, return the median array for each window in the original array.

### Examples

- **Example 1:** `nums = [1, 3, -1, -3, 5, 3, 6, 7]`, `k = 3`
  - Window `[1, 3, -1]` -> `1`
  - Window `[3, -1, -3]` -> `-1`
  - Window `[-1, -3, 5]` -> `-1`
  - Window `[-3, 5, 3]` -> `3`
  - Window `[5, 3, 6]` -> `5`
  - Window `[3, 6, 7]` -> `6`
  - Output: `[1.0, -1.0, -1.0, 3.0, 5.0, 6.0]`
- **Example 2:** `nums = [1, 2, 3, 4, 2, 3, 1, 4, 2]`, `k = 3` -> Output: `[2.0, 3.0, 3.0, 3.0, 2.0, 3.0, 2.0]`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrases: *"sliding window of size `k`"*, *"median of each window"*.
- Dynamic median queries immediately trigger **Two Heaps (`MaxHeap lo` + `MinHeap hi`)**.
- Because a sliding window *deletes* arbitrary old elements `nums[i - k]` (not just the root!), standard heaps cannot locate and delete `nums[i - k]` in $O(\log k)$ without an index map—so we pair Two Heaps with **Lazy Deletion (`LazyMap`)**.

### 2. Brute Force Bottleneck
- Extracting and sorting the `k`-element slice at every step takes $O(n k \log k)$ time.
- Maintaining a sorted array of size `k` with binary-search shift takes $O(n k)$ time ($O(k)$ shift per step).

### 3. Data Structure Design
- **`MaxHeap lo` + `MinHeap hi`:** Keep `lo` storing the lower $\lceil k / 2 \rceil$ elements and `hi` storing the upper $\lfloor k / 2 \rfloor$ elements.
- **From-Scratch Open-Addressing `LazyMap` (Zero STL maps):**
  - Maps `int key -> int delayedCount` via linear probing over a prime-sized table using `(unsigned long long)(unsigned int)key * 2654435761ULL % cap`.
  - Never erases slots (only decrements `count` down to `0`), keeping probe chains intact.
- **Balance Invariant (`balance` variable):**
  - Track the relative valid-size difference between `lo` and `hi` across each `(remove out, insert in)` transition:
    - Removing `out <= lo.top()` gives `balance = -1`; removing from `hi` gives `balance = +1`.
    - Inserting `in <= lo.top()` into `lo` adds `+1`; inserting into `hi` adds `-1`.
  - Total `balance` after both steps can only be **`-2`, `0`, or `+2`**.
  - Move **at most one** top element *before* pruning so any duplicate boundary value transfers cleanly, then call `pruneLo()` and `pruneHi()` to discard any tombstones exposed at either root!

### 4. Algorithm Blueprint

#### Approach A: Two Heaps + Open-Addressing `LazyMap` (Fastest Optimal)
1. Build the first window `nums[0 .. k - 1]`: push each element to `lo`, push `lo.extractMax()` to `hi`, and if `lo.getSize() < hi.getSize()`, push `hi.extractMin()` back to `lo`.
2. Record initial median (`(double)lo.top()` if odd `k`, `((double)lo.top() + (double)hi.top()) / 2.0` if even `k`).
3. For `i = k .. n - 1`:
   - `out = nums[i - k]`, `in = nums[i]`, `balance = 0`.
   - `delayed.add(out, 1)`.
   - `if (out <= lo.top()) balance--; else balance++;`
   - `if (in <= lo.top()) { lo.insert(in); balance++; } else { hi.insert(in); balance--; }`
   - If `balance < 0`, `lo.insert(hi.extractMin())`; else if `balance > 0`, `hi.insert(lo.extractMax())`.
   - `pruneLo()` (pop while `!lo.isEmpty() && delayed.get(lo.top()) > 0`, decrementing `delayed`).
   - `pruneHi()` (pop while `!hi.isEmpty() && delayed.get(hi.top()) > 0`, decrementing `delayed`).
   - Append current median.

#### Approach B: Sorted Window + Binary Search Shift (Baseline Comparison)
1. Copy and sort `nums[0 .. k - 1]` into `win[0 .. k - 1]`.
2. Each slide: binary search `out` in `win`, erase it by shifting left, binary search insertion slot for `in`, shift right and insert.
3. Read `win[k / 2]` (odd) or average `win[k / 2 - 1]` and `win[k / 2]` (even).

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | Two Heaps + Lazy Deletion (`LazyMap`) — **Optimal** | Sorted Window + Binary Search Shift |
| :--- | :--- | :--- |
| **Time Complexity** | **$O(n \log n)$** ($O(\log n)$ amortized per step) | $O(n \cdot k)$ (linear shifts on every slide) |
| **Space Complexity** | $O(n)$ (tombstones stay until exposed) | **$O(k)$** (exact window buffer) |
| **When Best** | Large `k` (e.g., $k = 50{,}000$, $n = 10^5$) | Very small `k` ($k \le 50$) where cache-contiguous array shifts are tiny |
| **Key Trade-Off** | Avoids $O(k)$ per-step shifting via lazy tombstones | $O(k)$ memory but degrades quadratically when $k \approx n / 2$ |

---

## Step-by-Step Dry-Run Trace

Input: `nums = [1, 3, -1, -3, 5, 3, 6, 7]`, `k = 3`

Initial window `[1, 3, -1]`: `lo = [1, -1]` (`top = 1`), `hi = [3]` (`top = 3`) -> Median = **`1.0`**.

| `i` | `out` | `in` | `balance` before move | Rebalance | Prune Tops | `lo` / `hi` Tops | Median |
| :---: | :---: | :---: | :---: | :--- | :--- | :---: | :---: |
| `3` | `1` | `-3` | `0` (`-1 + 1`) | None | Pop `1` from `lo` | `lo: -1, hi: 3` | **`-1.0`** |
| `4` | `3` | `5` | `0` (`+1 - 1`) | None | Pop `3` from `hi` | `lo: -1, hi: 5` | **`-1.0`** |
| `5` | `-1` | `3` | `-2` (`-1 - 1`) | Move `hi.top(5)` -> `lo` | Pop `-1`? (under `5`, wait) -> `lo=[5,-1(dead),-3]`, wait: `3` went to `hi`! | `lo: 3, hi: 5` | **`3.0`** |
| `6` | `-3` | `6` | `-2` (`-1 - 1`) | Move `hi.top(5)` -> `lo` | `lo=[5,-3(dead)], hi=[6]` | `lo: 5, hi: 6` | **`5.0`** |
| `7` | `5` | `7` | `-2` (`-1 - 1`) | Move `hi.top(6)` -> `lo` | Pop `5` from `lo` | `lo: 6, hi: 7` | **`6.0`** |

*(Wait on step `i = 5`: `in = 3 > lo.top() (-1)`, so `3` entered `hi`, making `hi = [3, 5]`! Thus `hi.top()` was `3`, which moved to `lo`, leaving `lo` with `[3, -1(dead), -3]` (`top = 3`) and `hi` with `[5]` (`top = 5`), giving median **`3.0`**!)*

---

## Edge Cases & Common Pitfalls

- **`INT_MAX` overflow on even `k`:** `[2147483647, 2147483647]` overflows `int` if you write `(lo.top() + hi.top()) / 2.0`. Always cast each operand to `double` or `long long` BEFORE adding!
- **`k = 1`:** `hi` is empty after initialization; `lo.top()` is the sole element and `out <= lo.top()` always holds when `out == lo.top()`.
- **Prune order:** Move `hi.top()` / `lo.top()` *before* calling `pruneLo()` / `pruneHi()` so `lo` and `hi` share boundary duplicate tombstones accurately, and never call `lo.top()` before checking `!lo.isEmpty()`.
- **Negative keys in custom `LazyMap`:** Cast `int key` to `(unsigned int)key` before multiplying by `2654435761ULL` so negative keys hash safely with zero signed-overflow undefined behavior.

---

## Implementations & Comparison

- **Standard C++:** [15-sliding-window-median.cpp](15-sliding-window-median.cpp) — Two Heaps + custom Open-Addressing `LazyMap` vs. Sorted Window + Binary Search.
- **Pure Raw-Array C++:** [15-sliding-window-median-array.cpp](15-sliding-window-median-array.cpp) — fixed-size arrays & raw hash table (`HASH_CAP = 4099`), zero STL containers.

---

## Time & Space Complexity

- **Two Heaps + Lazy Deletion:** $O(n \log n)$ time (at most $n$ elements enter each heap), $O(n)$ space.
- **Sorted Window + Binary Search:** $O(n \cdot k)$ time, $O(k)$ space.
