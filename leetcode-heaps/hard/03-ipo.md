# 03. IPO (LeetCode #502)

- **Difficulty:** Hard
- **Reference:** [LeetCode 502 — IPO](https://leetcode.com/problems/ipo/)

---

## Problem Statement

You have initial capital `w` and can complete at most `k` distinct projects. Project `i` requires minimum capital `capital[i]` to start and yields pure profit `profits[i]` (added directly to your capital upon completion). Return the **maximum** capital you can accumulate.

---

## Pattern Recognition & Intuition

- **Dual-Heap Greedy (Unlock by Min-Heap, Pick by Max-Heap):**
  1. Put all projects `(capital[i], profits[i])` into a **Min-Heap ordered by `capital`**.
  2. Maintain a **Max-Heap ordered by `profit`** for all currently *affordable* projects (`capital <= w`).
  3. For each of up to `k` rounds:
     - Move every project with `capital <= w` from the Min-Heap into the Max-Heap.
     - If the Max-Heap is empty, no more projects are affordable — stop early.
     - Otherwise, pop the highest-profit project and add its profit to `w`.

---

## Step-by-Step Trace (`k = 2, w = 0, profits = [1, 2, 3], capital = [0, 1, 1]`)

1. Round 1 (`w = 0`): unlock `(cap=0, prof=1)` -> pick profit `1` -> `w = 1`.
2. Round 2 (`w = 1`): unlock `(cap=1, prof=2)` and `(cap=1, prof=3)` -> pick profit `3` -> `w = 4`.
3. Done (`k = 2` projects completed) -> return `4`.

---

## Time & Space Complexity

- **Time Complexity:** $O((n + k) \log n)$ — each project enters and leaves each heap at most once.
- **Space Complexity:** $O(n)$ across both heaps.

---

## Implementations

- **Standard C++:** [03-ipo.cpp](03-ipo.cpp)
- **Pure Raw-Array C++:** [03-ipo-array.cpp](03-ipo-array.cpp)
