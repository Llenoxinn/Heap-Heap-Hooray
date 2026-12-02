# 03. Take Gifts From the Richest Pile — Black-Box ADT (LC #2558)

- **LeetCode Problem:** LC #2558
- **Difficulty:** Easy
- **Pattern:** Greedy Max-Heap Extract-Modify-Reinsert (Black-Box ADT)
- **ADT Header:** [`heap_adt.hpp`](../heap_adt.hpp)
- **Reference:** [LeetCode 2558 — Take Gifts From the Richest Pile](https://leetcode.com/problems/take-gifts-from-the-richest-pile/)

---

## Problem Statement

Given an array `gifts` where `gifts[i]` is the number of gifts in pile `i`, every second for `k` seconds pick the pile with the **maximum** number of gifts, replace it with $\lfloor \sqrt{x} \rfloor$, and return the total number of gifts remaining after `k` seconds.

### Examples

- `gifts = [25, 64, 9, 4, 100], k = 4` -> `29`
- `gifts = [1, 1, 1, 1], k = 4` -> `4`

---

## Black-Box ADT Contract Used

`pickGifts<MaxHeapADT>` uses ONLY the public operations in [`heap_adt.hpp`](../heap_adt.hpp):

| Method | Purpose in Solution | Complexity (`BinaryHeap`) | Complexity (`DaryHeap`, $d=4$) |
| :--- | :--- | :---: | :---: |
| `push(long long val)` | Load piles and insert `floorSqrt(richest)` | $O(\log_2 n)$ | $O(\log_4 n)$ |
| `top()` | Peek the richest pile (`<= 1` early exit!) | **$O(1)$** | **$O(1)$** |
| `pop()` | Extract the richest pile and drain final sum | $O(\log_2 n)$ | $O(4 \log_4 n)$ |
| `isEmpty()` | Guard empty inputs and drain loop | $O(1)$ | $O(1)$ |

---

## Step-by-Step Thinking Process

1. **Spot the Trigger:** Repeatedly picking the maximum pile, reducing it to `floor(sqrt(x))`, and placing it back calls for `MaxHeapADT`.
2. **Design:** Because black-box `HeapADT` hides `items[]`, we sum remaining gifts at the end by draining `while (!heap.isEmpty()) sum += heap.pop();` and use `top() <= 1` for an early break!
3. **Algorithm Blueprint:**
   - Push every `gifts[i]` as `long long` into `MaxHeapADT heap`.
   - For `step = 0 .. k - 1`:
     - If `heap.isEmpty() || heap.top() <= 1`, `break`.
     - `long long richest = heap.pop();`
     - `heap.push(floorSqrt(richest));`
   - Drain `!heap.isEmpty()` accumulating `long long total`.

---

## Step-by-Step Dry-Run Trace

Input: `gifts = [25, 64, 9, 4, 100]`, `k = 4`

| Second | `top()` | `pop()` -> `floorSqrt` | `push(...)` | Sorted View After |
| :---: | :---: | :---: | :---: | :--- |
| 1 | `100` | `100 -> 10` | `10` | `[64, 25, 10, 9, 4]` |
| 2 | `64` | `64 -> 8` | `8` | `[25, 10, 9, 8, 4]` |
| 3 | `25` | `25 -> 5` | `5` | `[10, 9, 8, 5, 4]` |
| 4 | `10` | `10 -> 3` | `3` | `[9, 8, 5, 4, 3]` |

Draining all 5 piles sums to `9 + 8 + 5 + 4 + 3 =` **`29`**.

---

## `BinaryHeap` (2-ary) vs. `DaryHeap` (4-ary) Trade-Offs

| Metric | `BinaryMaxHeap<long long>` ($d=2$) | `DaryMaxHeap<long long>` ($d=4$) |
| :--- | :--- | :--- |
| **`push` Height** | $\log_2 n$ parent jumps | $\log_4 n$ parent jumps (half as many levels) |
| **Drain Phase (`n` `pop`s)** | $\le 2 n \log_2 n$ comparisons | $\le 4 n \log_4 n = 2 n \log_2 n$ comparisons |
| **Decoupling Proof** | Identical code compiles & outputs identical `long long` totals on both backends | Same |

---

## Edge Cases

- **32-bit `int` sum overflow:** Stores `long long` in `MaxHeapADT` and accumulates into `long long total`.
- **All piles `<= 1`:** `heap.top() <= 1` breaks immediately without running `k` redundant steps.
- **`k = 0` or empty input:** Loop skips cleanly; sums existing piles (or `0`).

---

## Implementation

- **Black-Box ADT C++:** [03-take-gifts-from-the-richest-pile.cpp](03-take-gifts-from-the-richest-pile.cpp) — tests `BinaryMaxHeap<long long>` and `DaryMaxHeap<long long>`.
