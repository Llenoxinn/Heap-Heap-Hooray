# 02. Last Stone Weight (LeetCode #1046)

- **Difficulty:** Easy
- **Pattern:** Greedy Max-Heap Simulation
- **Reference:** [LeetCode 1046 — Last Stone Weight](https://leetcode.com/problems/last-stone-weight/)

---

## 1. Problem Statement

You are given an array of positive integers `stones` where `stones[i]` is the weight of the `i`-th stone. On each turn, pick the **two heaviest stones** (`y >= x`) and smash them together:
- If `x == y`, both stones are completely destroyed.
- If `x != y`, stone `x` is destroyed and stone `y` becomes a new stone of weight `y - x`.

Repeat until at most one stone remains. Return the weight of that last stone, or `0` if none remain.

---

## 2. How to Approach This Problem (Mental Model)

### Brute Force First (Why It's Too Slow)
You could sort the array, take the last two elements, push `y - x` back, and re-sort the array on every turn. That takes $O(n^2 \log n)$ (or $O(n^2)$ if you scan linearly for the top 2 each turn).

### The "Aha!" Moment (Why Heap?)
Notice the two repeating operations:
1. Repeatedly **extract the maximum** (twice per turn).
2. Repeatedly **insert a new dynamic value** (`y - x`) back into the pool.

Whenever a simulation repeatedly removes the largest (or smallest) element(s) and pushes a modified result back in, a **Heap** drops each round from $O(n)$ down to **$O(\log n)$**.

### Min-Heap vs. Max-Heap Decision Rule
- We always need the **two heaviest** stones -> use a **Max-Heap**.
- First `extractMax()` gives `y` (heaviest), second `extractMax()` gives `x` (second heaviest), so `y >= x` is guaranteed automatically!

### Step-by-Step Algorithm (Plain English)
1. Insert every stone weight into a `MaxHeap`.
2. While `heap.getSize() > 1`:
   - `y = heap.extractMax()`
   - `x = heap.extractMax()`
   - If `y != x`, `heap.insert(y - x)`.
3. When the loop ends, `heap.getSize()` is either `1` or `0`:
   - If `1`, return `heap.extractMax()`.
   - If `0`, return `0`.

### Key Invariants & Edge Cases
- **Why does the loop always terminate?** Every iteration removes **2** stones and inserts at most **1** stone, so `heap.getSize()` strictly decreases by 1 or 2 every round (at most `n - 1` rounds).
- **Single stone (`[1]`):** The `while (size > 1)` loop doesn't run; returns `1`.
- **All stones cancel out (`[5, 5]`):** Both are destroyed, `size` becomes `0`; returns `0`.

---

## 3. Detailed Step-by-Step Trace

Input: `stones = [2, 7, 4, 1, 8, 1]`

Initial Max-Heap (sorted view): `[8, 7, 4, 2, 1, 1]` (root = `8`)

| Round | Pop `y` (1st Max) | Pop `x` (2nd Max) | Smash Result (`y - x`) | Push Back? | Heap After Round (sorted view) |
| :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | `8` | `7` | `8 - 7 = 1` | Push `1` | `[4, 2, 1, 1, 1]` |
| 2 | `4` | `2` | `4 - 2 = 2` | Push `2` | `[2, 1, 1, 1]` |
| 3 | `2` | `1` | `2 - 1 = 1` | Push `1` | `[1, 1, 1]` |
| 4 | `1` | `1` | `1 - 1 = 0` | Destroyed | `[1]` |

Loop stops because `size == 1`. Return **`1`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(n \log n)$
  - Building the heap via `n` inserts takes $O(n \log n)$.
  - At most `n - 1` smash rounds, each performing 2 extracts and up to 1 insert ($O(\log n)$ each).
- **Space Complexity:** $O(n)$ to store up to `n` stones in the Max-Heap.

---

## 5. Pattern Transfer (Related LeetCode Problems)

This **extract-top-elements -> combine/reduce -> re-insert** loop is the exact template for:
- **LC #2558 — Take Gifts From the Richest Pile** (extract 1 max, push `floor(sqrt(x))`)
- **LC #2335 — Minimum Amount of Time to Fill Cups** (extract 2 maxes, decrement both, push back)
- **LC #1167 — Minimum Cost to Connect Sticks** (same loop with a **Min-Heap**, combining the 2 *smallest* sticks)

---

## 6. Implementations

- **Standard C++:** [02-last-stone-weight.cpp](02-last-stone-weight.cpp) — custom 1-indexed `MaxHeap` backed by `std::vector`.
- **Pure Raw-Array C++:** [02-last-stone-weight-array.cpp](02-last-stone-weight-array.cpp) — zero STL containers; uses fixed-size `int items[MAX]` and raw `int stones[], int n`.
