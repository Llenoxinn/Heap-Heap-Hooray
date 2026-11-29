# 06. The Skyline Problem (LeetCode #218)

- **Difficulty:** Hard
- **Reference:** [LeetCode 218 — The Skyline Problem](https://leetcode.com/problems/the-skyline-problem/)

---

## Problem Statement

Given `buildings` where `buildings[i] = [left_i, right_i, height_i]`, return the skyline formed by these buildings as a sorted list of key points `[x, y]` marking where the horizontal skyline height changes (ending at ground height `0`, with no consecutive equal heights).

---

## Pattern Recognition & Intuition

- **Sweep-Line + Max-Heap with Lazy Deletion:**
  1. Convert each building `[L, R, H]` into two events: **start** `(L, H, 0)` and **end** `(R, H, 1)`.
  2. Sort events by `x`; on ties, process **starts before ends**, **taller starts first**, and **shorter ends first**.
  3. Seed a **Max-Heap** with ground sentinel `0`. On start, insert `H`; on end, mark `H` for lazy deletion. Prune stale heights at the root; whenever `currMax != prevMax`, emit `[x, currMax]`.

---

## Step-by-Step Trace (`[[2, 9, 10], [3, 7, 15], [5, 12, 12], [15, 20, 10], [19, 24, 8]]`)

- `x=2` (+10) -> `[2, 10]`
- `x=3` (+15) -> `[3, 15]`
- `x=5` (+12) -> still 15
- `x=7` (-15) -> `[7, 12]`
- `x=9` (-10, lazy) -> still 12
- `x=12` (-12, prunes stale 10) -> `[12, 0]`
- `x=15` (+10) -> `[15, 10]`, `x=19` (+8), `x=20` (-10) -> `[20, 8]`, `x=24` (-8) -> `[24, 0]`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ for event sorting and heap operations.
- **Space Complexity:** $O(n)$ for events, Max-Heap, and lazy deletion tracking.

---

## Implementations

- **Standard C++:** [06-the-skyline-problem.cpp](06-the-skyline-problem.cpp)
- **Pure Raw-Array C++:** [06-the-skyline-problem-array.cpp](06-the-skyline-problem-array.cpp)
