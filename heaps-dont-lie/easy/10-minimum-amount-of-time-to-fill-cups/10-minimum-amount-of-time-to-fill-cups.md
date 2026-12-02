# 10. Minimum Amount of Time to Fill Cups (LC #2335)

- **LeetCode Problem:** LC #2335
- **Difficulty:** Easy
- **Pattern:** Greedy Max-Heap Pair Reduction / $O(1)$ Closed-Form Lower Bound
- **Reference:** [LeetCode 2335 — Minimum Amount of Time to Fill Cups](https://leetcode.com/problems/minimum-amount-of-time-to-fill-cups/)

---

## Problem Statement

You have a water dispenser that can dispense cold, warm, and hot water. Every second, you can either fill up **2 cups with different types of water**, or **1 cup of any type of water**.

You are given a 0-indexed integer array `amount` of length `3` where `amount[0]`, `amount[1]`, and `amount[2]` denote the number of cold, warm, and hot water cups you need to fill respectively. Return the **minimum** number of seconds needed to fill up all the cups.

### Examples

- **Example 1:** `amount = [1, 4, 2]` -> Output: `4`
  - Second 1: cold & warm -> `[0, 3, 2]`
  - Second 2: warm & hot -> `[0, 2, 1]`
  - Second 3: warm & hot -> `[0, 1, 0]`
  - Second 4: warm -> `[0, 0, 0]`
- **Example 2:** `amount = [5, 4, 4]` -> Output: `7`
- **Example 3:** `amount = [5, 0, 0]` -> Output: `5`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrases: *"2 cups with different types"*, *"minimum number of seconds"*.
- To minimize leftover single-cup seconds at the end, we must maximize pairing opportunities—meaning we always pair the **two largest remaining demands** each second. That is a direct **Greedy Max-Heap** pattern.

### 2. Brute Force Bottleneck
- Trying every possible pairing choice per second via BFS/DP over `(a, b, c)` explores up to $O(A \cdot B \cdot C)$ states.

### 3. Data Structure Design
- **Custom Max-Heap (size <= 3):** Stores positive remaining counts. Each second, pop up to two largest counts, decrement each by `1`, and push back any non-zero remainders.
- **Closed-Form $O(1)$ Math Bound:** Look at two hard lower bounds:
  1. You can fill at most **1** cup of the dominant type per second, so `seconds >= maxVal`.
  2. You can fill at most **2** total cups per second, so `seconds >= ceil(sum / 2) = (sum + 1) / 2`.
  - **Proof of tightness (`ans = max(maxVal, (sum + 1) / 2)`):**
    - If `maxVal >= (sum - maxVal)`, pairing the largest type with every unit of the two smaller types leaves only the largest type remaining -> exact cost `maxVal`.
    - Otherwise, the largest type never sits strictly larger than the remaining sum by more than 1 after pairing, so every second until at most 1 cup remains pairs 2 distinct types -> exact cost `(sum + 1) / 2`.

### 4. Algorithm Blueprint

#### Approach A: Custom Max-Heap Simulation
1. Push every positive `amount[i]` into a 1-indexed `MaxHeap`.
2. Initialize `seconds = 0`.
3. While `!heap.isEmpty()`:
   - Pop `first = heap.extractMax()`.
   - If `!heap.isEmpty()`:
     - Pop `second = heap.extractMax()`.
     - If `second - 1 > 0`, `heap.insert(second - 1)`.
   - If `first - 1 > 0`, `heap.insert(first - 1)`.
   - `seconds++`.
4. Return `seconds`.

#### Approach B: $O(1)$ Closed-Form Greedy Bound (Fastest Optimal)
1. Compute `maxVal = max(amount[0], max(amount[1], amount[2]))` and `total = amount[0] + amount[1] + amount[2]`.
2. Return `max(maxVal, (total + 1) / 2)`.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | Custom `MaxHeap` Simulation | $O(1)$ Closed-Form Bound |
| :--- | :--- | :--- |
| **Time Complexity** | $O(S \log 3) = O(S)$ ($S = \text{sum}$) | **$O(1)$** |
| **Space Complexity** | $O(1)$ (heap size <= 3) | **$O(1)$** |
| **Generalization** | Works even if generalized to $k$ types and $m$ cups/sec | Exact for $2$ cups/sec across $n$ types |
| **Key Trade-Off** | Directly simulates schedule; easy to trace & print steps | Instant answer regardless of input scale ($10^9$ counts) |

---

## Step-by-Step Dry-Run Trace

Input: `amount = [5, 4, 4]`

### Max-Heap Simulation Trace
| Second | Pop `first` | Pop `second` | Remaining Non-Zero Pushed | Heap After Step (sorted) |
| :---: | :---: | :---: | :--- | :--- |
| 1 | `5` | `4` | `4, 3` | `[4, 4, 3]` |
| 2 | `4` | `4` | `3, 3` | `[3, 3, 3]` |
| 3 | `3` | `3` | `2, 2` | `[3, 2, 2]` |
| 4 | `3` | `2` | `2, 1` | `[2, 2, 1]` |
| 5 | `2` | `2` | `1, 1` | `[1, 1, 1]` |
| 6 | `1` | `1` | *(none)* | `[1]` |
| 7 | `1` | *(empty)* | *(none)* | `[]` |

Result: **`7`** seconds.
Math Formula Check: `maxVal = 5`, `total = 13`, `(13 + 1) / 2 = 7` -> `max(5, 7) =` **`7`**.

---

## Edge Cases & Common Pitfalls

- **All zeros (`[0, 0, 0]`):** Do NOT insert `0` into the `MaxHeap`; return `0`.
- **Single non-zero type (`[5, 0, 0]`):** Must only decrement one cup per second (`seconds = 5`).
- **Large counts (`[10^9, 10^9, 10^9]`):** The $O(1)$ formula handles huge integers instantly if using `long long` for `total` (whereas simulation loops $1.5 \times 10^9$ times).

---

## Implementations & Comparison

- **Standard C++:** [10-minimum-amount-of-time-to-fill-cups.cpp](10-minimum-amount-of-time-to-fill-cups.cpp) — custom `MaxHeap` simulation vs. $O(1)$ closed-form optimal.
- **Pure Raw-Array C++:** [10-minimum-amount-of-time-to-fill-cups-array.cpp](10-minimum-amount-of-time-to-fill-cups-array.cpp) — raw `int amount[3]` and fixed-size heap, zero STL containers.

---

## Time & Space Complexity

- **Max-Heap Simulation:** $O(S)$ time where $S = \sum \text{amount}[i]$, $O(1)$ space.
- **Closed-Form Optimal:** $O(1)$ time, $O(1)$ space.
