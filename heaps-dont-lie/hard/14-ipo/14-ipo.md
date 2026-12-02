# 14. IPO (LC #502)

- **LeetCode Problem:** LC #502
- **Difficulty:** Hard
- **Pattern:** Dual-Heap Greedy (Min-Heap Capital + Max-Heap Profit) / Sort + Single Max-Heap
- **Reference:** [LeetCode 502 — IPO](https://leetcode.com/problems/ipo/)

---

## Problem Statement

Suppose LeetCode will start its IPO soon. In order to sell a good price of its shares to Venture Capital, LeetCode would like to work on some projects to increase its capital before the IPO. Since it has limited resources, it can only finish **at most `k` distinct projects** before the IPO.

You are given `n` projects where the `i`-th project has a pure profit `profits[i]` and a minimum capital of `capital[i]` is needed to start it. Initially, you have `w` capital. When you finish a project, you will obtain its pure profit and the profit will be **added** to your total capital (you do not spend `capital[i]`).

Pick a list of **at most `k` distinct projects** from given projects to **maximize your final capital**, and return the final maximized capital.

### Examples

- **Example 1:** `k = 2, w = 0, profits = [1, 2, 3], capital = [0, 1, 1]` -> Output: `4`
  - Initially `w = 0`, only project `0` (`cap=0, profit=1`) is affordable -> `w = 0 + 1 = 1`.
  - With `w = 1`, projects `1` (`profit=2`) and `2` (`profit=3`) unlock -> pick project `2` -> `w = 1 + 3 = 4`.
- **Example 2:** `k = 3, w = 0, profits = [1, 2, 3], capital = [0, 1, 2]` -> Output: `6`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Two opposing constraints at every step:
  1. **Unlock feasibility:** Which projects satisfy `capital[i] <= w`? (Need **minimum `capital[i]`** next.)
  2. **Greedy payoff:** Among unlocked projects, which gives the **maximum `profits[i]`**? (Because profits are non-negative, `w` monotonically increases—once unlocked, a project never becomes locked again!)

### 2. Brute Force Bottleneck
- Scanning all `n` projects on every one of the `k` picks to find the max affordable profit takes $O(k \cdot n)$ time.

### 3. Data Structure Design
- **Dual-Heap Design:**
  - `locked` (`MinHeap` keyed by `capital`): Holds `{cap, profit}` of projects not yet affordable.
  - `available` (`MaxHeap` keyed by `profit`): Holds profits of all projects whose `capital <= w`.
- **Fastest Optimal Design (Sort by Capital + Single `MaxHeap`):**
  - Instead of popping `locked` $n$ times with $O(\log n)$ heapify overhead, sort the `projects[]` array once by ascending `capital` using MergeSort, then advance a single linear pointer `idx` while `projects[idx].cap <= w`!
  - Every project is inserted into `available` **at most once**, cutting total heap operations in half and improving cache locality.

### 4. Algorithm Blueprint

#### Approach A: Dual-Heap (`CapitalMinHeap` + `ProfitMaxHeap`)
1. Insert all `{capital[i], profits[i]}` into `locked` (`MinHeap`).
2. Repeat `step = 0 .. k - 1`:
   - While `!locked.isEmpty() && locked.getMin().cap <= currW`:
     - `available.insert(locked.extractMin().profit)`.
   - If `available.isEmpty()`, break early.
   - `currW += available.extractMax()`.
3. Return `currW`.

#### Approach B: Sort by Capital + Single `ProfitMaxHeap` (Fastest Optimal)
1. Pair `{capital[i], profits[i]}` into `projects[]` and MergeSort by ascending `cap`.
2. Initialize `idx = 0`, `currW = w`, and empty `ProfitMaxHeap available`.
3. Repeat `step = 0 .. k - 1`:
   - While `idx < n && projects[idx].cap <= currW`:
     - `available.insert(projects[idx].profit)`.
     - `idx++`.
   - If `available.isEmpty()`, break early.
   - `currW += available.extractMax()`.
4. Return `currW`.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | Dual-Heap (`MinHeap` + `MaxHeap`) | Sort by Capital + Single `MaxHeap` |
| :--- | :--- | :--- |
| **Time Complexity** | $O(n \log n + k \log n)$ | **$O(n \log n + k \log n)$** (half the heap operations) |
| **Space Complexity** | $O(n)$ (2 heaps) | $O(n)$ (1 array + 1 heap) |
| **Streaming / Dynamic Projects** | Can insert new locked projects dynamically | Requires all projects upfront before sorting |
| **Key Trade-Off** | Pure priority-queue design | Faster in practice due to sequential scan & single heap |

---

## Step-by-Step Dry-Run Trace

Input: `k = 2, w = 0`, projects `(cap, prof)`: `(0, 1), (1, 2), (1, 3)`

| Round | `currW` | Unlocked (`cap <= currW`) | `available` (Max-Heap) | Picked Profit | New `currW` |
| :---: | :---: | :--- | :--- | :---: | :---: |
| 1 | `0` | `(0, 1)` | `[1]` | `1` | `1` |
| 2 | `1` | `(1, 2), (1, 3)` | `[3, 2]` | `3` | **`4`** |

Loop finishes `k = 2` rounds -> Return **`4`**.

---

## Edge Cases & Common Pitfalls

- **Initial capital too small for any project (`w = 0, capital = [1, 2]`):** `available` stays empty -> `break` early and return initial `w`.
- **`k > n`:** Once all projects are consumed, `available.isEmpty()` breaks cleanly instead of reading empty sentinel values.
- **Zero-profit project unlocking later projects:** Even if `profit == 0`, `w` stays unchanged; `available.isEmpty()` only stops when no affordable projects remain.
- **Capital overflow:** Maintain `currW` as `long long` so high cumulative profits never overflow 32-bit `int`.

---

## Implementations & Comparison

- **Standard C++:** [14-ipo.cpp](14-ipo.cpp) — Dual-Heap vs. Custom MergeSort + Single `MaxHeap`.
- **Pure Raw-Array C++:** [14-ipo-array.cpp](14-ipo-array.cpp) — raw `Project[]` array, in-place MergeSort, and fixed-size heaps with zero STL containers.

---

## Time & Space Complexity

- **Time Complexity:** $O((n + k) \log n)$ for both approaches (every project enters `available` at most once and at most `k` extractions occur).
- **Space Complexity:** $O(n)$ across the project storage and priority queue.
