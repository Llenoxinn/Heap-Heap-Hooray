# 06. Last Stone Weight (LC #1046)

- **LeetCode Problem:** LC #1046
- **Difficulty:** Easy
- **Pattern:** Greedy Max-Heap Simulation / Bounded Bucket Counting
- **Reference:** [LeetCode 1046 — Last Stone Weight](https://leetcode.com/problems/last-stone-weight/)

---

## Problem Statement

You are given an array of positive integers `stones` where `stones[i]` is the weight of the `i`-th stone.

We are playing a game with the stones. On each turn, we choose the **heaviest two stones** and smash them together. Suppose the heaviest two stones have weights `x` and `y` with `x <= y`. The result of this smash is:
- If `x == y`, both stones are destroyed.
- If `x != y`, the stone of weight `x` is destroyed, and the stone of weight `y` has new weight `y - x`.

At the end of the game, there is **at most one** stone left. Return the weight of the last remaining stone. If there are no stones left, return `0`.

### Examples

- **Example 1:** `stones = [2, 7, 4, 1, 8, 1]` -> Output: `1`
  - Smash `8` and `7` -> push `1` -> `[2, 4, 1, 1, 1]`
  - Smash `4` and `2` -> push `2` -> `[2, 1, 1, 1]`
  - Smash `2` and `1` -> push `1` -> `[1, 1, 1]`
  - Smash `1` and `1` -> both destroyed -> `[1]`
- **Example 2:** `stones = [1]` -> Output: `1`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrase: *"heaviest two stones"*, *"smash them"*, *"new weight `y - x`"*.
- Repeatedly extracting the largest elements from a dynamic pool whose keys are modified and pushed back in is the classic **Greedy Max-Heap Simulation** trigger.

### 2. Brute Force Bottleneck
- **Naive Sorting:** Sort `stones` ($O(n \log n)$), remove the last two items, insert `y - x`, and re-sort every round -> $O(n^2 \log n)$ time.
- **Linear Scan:** Scan the array twice per round to find top 2 -> $O(n^2)$ time.

### 3. Data Structure Design
- **Max-Heap (1-indexed):** Supports `insert(val)` and `extractMax()` in $O(\log n)$ time and `getSize()` in $O(1)$.
- **Alternative Bounded Bucket Array:** When stone weights are bounded by a small maximum $W$ (e.g., $W \le 1000$ in LC #1046), a frequency array `bucket[0..W]` paired with a `carry` variable simulates smashing all duplicate pairs in $O(1)$ per weight value (`bucket[w] %= 2`).

### 4. Algorithm Blueprint

#### Approach A: Custom Max-Heap
1. Insert all weights from `stones` into a 1-indexed `MaxHeap`.
2. While `heap.getSize() > 1`:
   - `y = heap.extractMax()` (heaviest)
   - `x = heap.extractMax()` (second heaviest)
   - If `y != x`, call `heap.insert(y - x)`.
3. Return `heap.isEmpty() ? 0 : heap.extractMax()`.

#### Approach B: Bounded Bucket Counting (Fastest for Small $W$)
1. Find `maxW` across `stones` and fill `bucket[w]++`.
2. Initialize `carry = 0` (the single heaviest stone waiting for a lighter partner).
3. Sweep `w` from `maxW` down to `1`:
   - If `bucket[w] == 0`, continue.
   - If `carry > 0`:
     - Smash `carry` against one stone of weight `w`: `bucket[w]--`, `diff = carry - w`.
     - If `diff <= w`: if `diff > 0`, `bucket[diff]++`; set `carry = 0`.
     - Else (`diff > w`): keep `carry = diff` so it continues smashing against weight `w` (or smaller weights).
   - Now if `carry == 0` and `bucket[w] > 0`:
     - All pairs of weight `w` annihilate: `bucket[w] %= 2`.
     - If `bucket[w] == 1`, set `carry = w` and `bucket[w] = 0`.
4. Return `carry`.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | Custom `MaxHeap` Simulation | Counting / Bucket Sweep |
| :--- | :--- | :--- |
| **Time Complexity** | $O(n \log n)$ | **$O(n + W)$** ($W = \max(\text{stones})$) |
| **Space Complexity** | $O(n)$ | $O(W)$ |
| **When Best** | Arbitrary / huge stone weights ($W \le 10^9$) | Small bounded stone weights ($W \le 10^4$) |
| **Key Trade-Off** | Independent of weight range $W$; clean & general | Eliminates $\log n$ factor when $W$ is small |

---

## Step-by-Step Dry-Run Trace

Input: `stones = [2, 7, 4, 1, 8, 1]`

### Max-Heap Trace
| Round | Pop `y` | Pop `x` | `y - x` | Pushed? | Remaining Elements (sorted view) |
| :---: | :---: | :---: | :---: | :---: | :--- |
| Init | — | — | — | — | `[8, 7, 4, 2, 1, 1]` |
| 1 | `8` | `7` | `1` | Yes (`1`) | `[4, 2, 1, 1, 1]` |
| 2 | `4` | `2` | `2` | Yes (`2`) | `[2, 1, 1, 1]` |
| 3 | `2` | `1` | `1` | Yes (`1`) | `[1, 1, 1]` |
| 4 | `1` | `1` | `0` | No | `[1]` |

Result: **`1`**.

### Bucket Sweep Trace (`maxW = 8`)
Initial `bucket`: `bucket[1]=2, bucket[2]=1, bucket[4]=1, bucket[7]=1, bucket[8]=1`, `carry = 0`:
- `w = 8`: `bucket[8] = 1 % 2 = 1` -> `carry = 8, bucket[8] = 0`.
- `w = 7`: smash `8` & `7` -> `diff = 1 <= 7` -> `bucket[1]++` (now `3`), `carry = 0`.
- `w = 4`: `bucket[4] = 1` -> `carry = 4, bucket[4] = 0`.
- `w = 2`: smash `4` & `2` -> `diff = 2 <= 2` -> `bucket[2]++` (now `1`), `carry = 0`, then `bucket[2] = 1` -> `carry = 2`.
- `w = 1`: smash `2` & `1` (`bucket[1]` becomes `2`) -> `diff = 1 <= 1` -> `bucket[1]++` (`3`), `carry = 0`; `bucket[1] %= 2 = 1` -> `carry = 1`.
- Return **`1`**.

---

## Edge Cases & Common Pitfalls

- **Loop condition in Bucket Sweep:** If `carry = 10` and `bucket[4] = 2`, smashing one `4` leaves `diff = 6 > 4`, so `carry = 6` must smash the *second* `4` (`6 - 4 = 2`) before advancing `w` down! Using `while (bucket[w] > 0)` (not `if`) handles this correctly.
- **Empty or single-element input:** Returns `0` for empty, `stones[0]` for single element.
- **All stones cancel (`[5, 5]`):** Returns `0`, not `-1` or sentinel.
- **Large weights in Bucket Sweep:** Only run Bucket Sweep when `maxW` fits comfortably in memory (guard with a threshold or fall back to `MaxHeap`).

---

## Implementations & Comparison

- **Standard C++:** [06-last-stone-weight.cpp](06-last-stone-weight.cpp) — custom 1-indexed `MaxHeap` + Bucket Sweep comparison.
- **Pure Raw-Array C++:** [06-last-stone-weight-array.cpp](06-last-stone-weight-array.cpp) — fixed-size arrays (`#define MAX 1024`), zero STL containers.

---

## Time & Space Complexity

- **Max-Heap Approach:**
  - **Time:** $O(n \log n)$ — $n$ insertions plus up to $n - 1$ rounds of 2 extracts and 1 insert.
  - **Space:** $O(n)$ for the heap array.
- **Bucket Counting Approach:**
  - **Time:** $O(n + W)$ — one pass to populate buckets, one downward pass from $W$ to $1$ (each stone weight sum decreases strictly or drops to $0$).
  - **Space:** $O(W)$ for the bucket frequency array.
