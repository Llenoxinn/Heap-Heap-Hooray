# 20. Furthest Building You Can Reach (LC #1642)

- **LeetCode Problem:** LC #1642
- **Difficulty:** Medium
- **Pattern:** Regret Greedy (Bounded Min-Heap of Size $L$ vs. Max-Heap Reclaim)
- **Reference:** [LeetCode 1642 — Furthest Building You Can Reach](https://leetcode.com/problems/furthest-building-you-can-reach/)

---

## Problem Statement

You are given an integer array `heights` representing the heights of buildings, some `bricks`, and some `ladders`. You start your journey from building `0` and move to the next building by possibly using bricks or ladders.

While moving from building `i` to building `i + 1` (0-indexed):
- If the current building's height is **greater than or equal to** the next building's height, you do **not** need a ladder or bricks.
- If the current building's height is **less than** the next building's height, you can either use **one ladder** or **`heights[i + 1] - heights[i]` bricks**.

Return the **furthest building index** (0-indexed) you can reach if you use the given ladders and bricks optimally.

### Examples

- **Example 1:** `heights = [4, 2, 7, 6, 9, 14, 12]`, `bricks = 5`, `ladders = 1` -> Output: `4`
- **Example 2:** `heights = [4, 12, 2, 7, 3, 18, 20, 3, 19]`, `bricks = 10`, `ladders = 2` -> Output: `7`
- **Example 3:** `heights = [14, 3, 19, 3]`, `bricks = 17`, `ladders = 0` -> Output: `3`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrases: *"one ladder saves any climb height"*, *"limited bricks and ladders"*, *"furthest index"*.
- A ladder should always cover the **largest climbs** encountered along the prefix, while bricks pay for the **smaller climbs**—except we don't know future climb heights in advance!
- This triggers **Regret Greedy**: tentatively assign resources, and swap if a better trade appears.

### 2. Brute Force Bottleneck
- Trying bricks vs. ladder at every upward jump via recursion takes $O(2^n)$.
- Binary Searching the furthest index $m$ and sorting its positive jumps takes $O(n \log^2 n)$.

### 3. Data Structure Design
- **Strategy 1 (Fastest Optimal — Bounded `MinHeap` of Size `ladders`):**
  - Assume we always try using a **ladder** first for every upward climb `diff > 0` by pushing `diff` into a `MinHeap`.
  - As soon as `minHeap.getSize() > ladders`, we must downgrade the **smallest** ladder-covered climb (`minHeap.extractMin()`) to bricks (`bricks -= smallest`).
  - If `bricks < 0`, we cannot make the move from `i` to `i + 1`, so return `i` immediately!
- **Strategy 2 (Alternative — `MaxHeap` Brick-Reclaim Regret):**
  - Spend bricks immediately (`bricks -= diff`) and record `diff` in a `MaxHeap`.
  - Whenever `bricks < 0`, if `ladders > 0`, retroactively convert the **largest** past brick climb (`maxHeap.extractMax()`) into a ladder (`bricks += largest`, `ladders--`); otherwise return `i`.

### 4. Algorithm Blueprint

#### Approach A: Bounded Min-Heap of Size `ladders` (Fastest Optimal)
1. Initialize `MinHeap ladderClimbs` and `long long bricksLeft = bricks`.
2. For `i = 0 .. n - 2`:
   - `diff = heights[i + 1] - heights[i]`.
   - If `diff <= 0`, continue for free.
   - `ladderClimbs.insert(diff)`.
   - If `ladderClimbs.getSize() > ladders`:
     - `bricksLeft -= ladderClimbs.extractMin()`.
   - If `bricksLeft < 0`, return `i`.
3. Return `n - 1`.

#### Approach B: Max-Heap Brick-Reclaim Regret
1. Initialize `MaxHeap brickClimbs`, `long long bricksLeft = bricks`, `int laddersLeft = ladders`.
2. For `i = 0 .. n - 2`:
   - `diff = heights[i + 1] - heights[i]`.
   - If `diff <= 0`, continue.
   - `bricksLeft -= diff`, `brickClimbs.insert(diff)`.
   - If `bricksLeft < 0`:
     - If `laddersLeft == 0`, return `i`.
     - `bricksLeft += brickClimbs.extractMax()`.
     - `laddersLeft--`.
3. Return `n - 1`.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | Bounded `MinHeap` (Size $L$) — **Fastest Optimal** | `MaxHeap` Brick Reclaim | Binary Search on Index |
| :--- | :--- | :--- | :--- |
| **Time Complexity** | **$O(n \log L)$** (actually $O(n)$ when $L = 0$) | $O(n \log n)$ | $O(n \log^2 n)$ |
| **Space Complexity** | **$O(L)$** (never stores more than $L + 1$ climbs) | $O(n)$ | $O(n)$ |
| **Why Best** | Smaller heap bound ($L \le n$), early exit on first failure | Equally intuitive mirror strategy | Offline sorting per probe |

---

## Step-by-Step Dry-Run Trace

Input: `heights = [4, 2, 7, 6, 9, 14, 12]`, `bricks = 5`, `ladders = 1`

### Bounded Min-Heap Trace (`L = 1`)
| Step `i -> i+1` | Climb `diff` | Action | `ladderClimbs` | `bricksLeft` | Status |
| :---: | :---: | :--- | :--- | :---: | :--- |
| `0 -> 1` (`4 -> 2`) | `-2` | Free descent | `[]` | `5` | Reach `1` |
| `1 -> 2` (`2 -> 7`) | `+5` | Push `5` (`size = 1 <= 1`) | `[5]` | `5` | Reach `2` |
| `2 -> 3` (`7 -> 6`) | `-1` | Free descent | `[5]` | `5` | Reach `3` |
| `3 -> 4` (`6 -> 9`) | `+3` | Push `3`, pop min `3`, `bricks -= 3` | `[5]` | `2` | Reach `4` |
| `4 -> 5` (`9 -> 14`) | `+5` | Push `5`, pop min `5`, `bricks -= 5` | `[5]` | `-3 < 0` | **Stop at `4`** |

Result: **`4`**.

---

## Edge Cases & Common Pitfalls

- **`ladders = 0`:** Every positive jump is immediately popped from the `MinHeap` (since `1 > 0`) and paid with bricks—zero special-casing required!
- **`bricks` accumulation overflow:** If subtracting `diff` or refunding `extractMax()` in `MaxHeap`, keep `bricksLeft` as `long long`.
- **Flat or downhill-only buildings (`diff <= 0`):** Consume zero ladders and zero bricks; must still return `n - 1`.

---

## Implementations & Comparison

- **Standard C++:** [20-furthest-building-you-can-reach.cpp](20-furthest-building-you-can-reach.cpp) — Bounded `MinHeap` ($O(n \log L)$ optimal) vs. `MaxHeap` Reclaim ($O(n \log n)$).
- **Pure Raw-Array C++:** [20-furthest-building-you-can-reach-array.cpp](20-furthest-building-you-can-reach-array.cpp) — fixed-size `MinHeap` & `MaxHeap`, zero STL containers.

---

## Time & Space Complexity

- **Bounded Min-Heap (Optimal):** $O(n \log L)$ time where $L = \min(\text{ladders}, n)$, $O(L)$ space.
- **Max-Heap Regret:** $O(n \log n)$ time, $O(n)$ space.
