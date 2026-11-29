# 08. Furthest Building You Can Reach (LeetCode #1642)

- **Difficulty:** Medium
- **Reference:** [LeetCode 1642 — Furthest Building You Can Reach](https://leetcode.com/problems/furthest-building-you-can-reach/)

---

## Problem Statement

Given building heights `heights`, a count of `bricks`, and a count of `ladders`, move from building `i` to `i + 1`:
- If `heights[i + 1] <= heights[i]`, you move for free.
- Otherwise, you must spend either `heights[i + 1] - heights[i]` bricks or `1` ladder.

Return the **furthest building index** (0-indexed) you can reach.

---

## Pattern Recognition & Intuition

- **Regret / Swap Greedy with a Min-Heap:** Ladders should cover the **largest** climbs, while bricks should cover the **smallest** climbs.
- Walk left-to-right and push every positive climb `diff` into a **Min-Heap** representing climbs currently assigned to ladders.
- Whenever `ladderHeap.size > ladders`, pop the **smallest** climb from the Min-Heap and pay for it with `bricks` instead.
- The first time `bricks < 0`, you cannot make the jump from `i` to `i + 1`, so return `i`.

---

## Step-by-Step Trace (`heights = [4, 2, 7, 6, 9, 14, 12]`, `bricks = 5`, `ladders = 1`)

1. `4 -> 2`: free.
2. `2 -> 7` (`diff = 5`): push `5` -> heap `{5}` (size 1 <= 1 ladder).
3. `7 -> 6`: free.
4. `6 -> 9` (`diff = 3`): push `3` -> heap `{3, 5}`, size 2 > 1 -> pop `3` -> `bricks = 5 - 3 = 2`.
5. `9 -> 14` (`diff = 5`): push `5` -> heap `{5, 5}`, size 2 > 1 -> pop `5` -> `bricks = 2 - 5 = -3 < 0` -> stop at index **`4`**.

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log L)$ where $L = \text{ladders}$.
- **Space Complexity:** $O(L)$ for the Min-Heap.

---

## Implementations

- **Standard C++:** [08-furthest-building-you-can-reach.cpp](08-furthest-building-you-can-reach.cpp)
- **Pure Raw-Array C++:** [08-furthest-building-you-can-reach-array.cpp](08-furthest-building-you-can-reach-array.cpp)
