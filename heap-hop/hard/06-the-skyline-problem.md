# 06. The Skyline Problem (LeetCode #218)

- **Difficulty:** Hard
- **Pattern:** Sweep-Line + Max-Heap with Lazy Deletion
- **Reference:** [LeetCode 218 — The Skyline Problem](https://leetcode.com/problems/the-skyline-problem/)

---

## 1. Problem Statement

Given a list of rectangular buildings `buildings[i] = [left_i, right_i, height_i]`, compute the **skyline** contour formed by all buildings together, returned as sorted key points `[x, y]` where the horizontal skyline height changes. The final point ends at ground height `0`, and no two consecutive points may share the same height `y`.

---

## 2. How to Approach This Problem (Mental Model)

### Brute Force First (Why It's Impossible at Scale)
Marking the max height at every integer x-coordinate takes $O(N \cdot X)$, which fails instantly when coordinates reach $2^{31} - 1$.

### The "Aha!" Moment (Sweep a Vertical Line Left-to-Right!)
The skyline height can **only** change at a building's **left edge (`start`)** or **right edge (`end`)** — nowhere in between!
- Imagine sliding a vertical laser from left to right across those `2N` x-coordinates:
  - When the laser crosses a building's **left edge**, that building's height **enters** the active set.
  - When the laser crosses a building's **right edge**, that building's height **leaves** the active set.
  - At every x-coordinate, the skyline height is simply the **MAXIMUM height among all currently active buildings**!

### Min-Heap vs. Max-Heap Decision Rule + Lazy Deletion
- Shorter buildings are hidden behind taller ones -> we only care about the **tallest** active building -> **Max-Heap**!
- Because a building can end even when it is NOT at the root of the Max-Heap, we use **Lazy Deletion** (the exact same trick as **LC #480**): mark ended heights in `delayed[height]++` and prune stale roots before reading `getMax()`.
- **Ground Sentinel:** Insert `0` into the Max-Heap at the start and never remove it. Whenever all buildings end, the root naturally drops to `0` and emits `[x, 0]`!

### The Crucial Tie-Breaking Rules (When Two Events Share the Same `x`)
Getting tie-breaking right prevents 100% of "phantom step" bugs:
1. **Starts (`type = 0`) BEFORE Ends (`type = 1`):** If `[0, 2, 3]` ends at `x = 2` and `[2, 5, 3]` starts at `x = 2`, adding `3` before removing `3` keeps height `3` flat without falsely dipping to `0`!
2. **Among Starts at the same `x`, TALLER first (`a.height > b.height`):** If heights `10` and `15` both start at `x = 1`, processing `15` first emits `[1, 15]` once instead of emitting a bogus `[1, 10]` then `[1, 15]`.
3. **Among Ends at the same `x`, SHORTER first (`a.height < b.height`):** Processing shorter ends first ensures the tallest building keeps shielding them until it also ends, avoiding false intermediate drops.

### Step-by-Step Algorithm (Plain English)
1. Create `2N` events: `(left, height, START)` and `(right, height, END)`.
2. Sort events using the 3 tie-breaking rules above.
3. Insert ground sentinel `0` into `activeHeights` (`MaxHeap`); set `prevMax = 0`.
4. For each event `(x, height, type)`:
   - If `START`: insert `height` into `activeHeights`.
   - If `END`: increment `delayed[height]`.
   - Prune any root of `activeHeights` whose `delayed[top] > 0`.
   - `currMax = activeHeights.getMax()`.
   - If `currMax != prevMax`, emit `[x, currMax]` and set `prevMax = currMax`.

---

## 3. Detailed Step-by-Step Trace

Input: `[[2, 9, 10], [3, 7, 15], [5, 12, 12], [15, 20, 10], [19, 24, 8]]`

| Step | Event `(x, H, type)` | Action & Lazy Prune | Logical Active Set | `currMax` | `prevMax` | Emit? |
| :---: | :---: | :--- | :--- | :---: | :---: | :---: |
| 1 | `(2, 10, S)` | Insert `10` | `{10, 0}` | `10` | `0 -> 10` | **`[2, 10]`** |
| 2 | `(3, 15, S)` | Insert `15` | `{15, 10, 0}` | `15` | `10 -> 15` | **`[3, 15]`** |
| 3 | `(5, 12, S)` | Insert `12` | `{15, 12, 10, 0}` | `15` | `15` | — |
| 4 | `(7, 15, E)` | `delayed[15]++` -> prune `15` | `{12, 10, 0}` | `12` | `15 -> 12` | **`[7, 12]`** |
| 5 | `(9, 10, E)` | `delayed[10]++` (`12` at root) | `{12, 0}` (+ stale `10`) | `12` | `12` | — |
| 6 | `(12, 12, E)` | `delayed[12]++` -> prune `12` AND stale `10`! | `{0}` | `0` | `12 -> 0` | **`[12, 0]`** |
| 7 | `(15, 10, S)` | Insert `10` | `{10, 0}` | `10` | `0 -> 10` | **`[15, 10]`** |
| 8 | `(19, 8, S)` | Insert `8` | `{10, 8, 0}` | `10` | `10` | — |
| 9 | `(20, 10, E)` | `delayed[10]++` -> prune `10` | `{8, 0}` | `8` | `10 -> 8` | **`[20, 8]`** |
| 10 | `(24, 8, E)` | `delayed[8]++` -> prune `8` | `{0}` | `0` | `8 -> 0` | **`[24, 0]`** |

Final Output: **`[[2, 10], [3, 15], [7, 12], [12, 0], [15, 10], [20, 8], [24, 0]]`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ — sorting `2n` events takes $O(n \log n)$, and each building enters and exits the Max-Heap once ($O(n \log n)$ amortized).
- **Space Complexity:** $O(n)$ for the event array, Max-Heap, and lazy-deletion state.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #480 — Sliding Window Median** (same Heap + Lazy Deletion pattern)
- **LC #253 — Meeting Rooms II** (sweep-line + Min-Heap of active meeting end times)
- **LC #1851 — Minimum Interval to Include Each Query** (sort queries & intervals + Min-Heap of active interval lengths)

---

## 6. Implementations

- **Standard C++:** [06-the-skyline-problem.cpp](06-the-skyline-problem.cpp) — custom `MaxHeap` + `unordered_map<int, int> delayed` + `std::sort`.
- **Pure Raw-Array C++:** [06-the-skyline-problem-array.cpp](06-the-skyline-problem-array.cpp) — zero STL containers; uses manual `quickSortEvents` and a `bool active[MAX]` array indexed by building `id` for $O(1)$ lazy deletion without a hash map!
