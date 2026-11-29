# 02. Last Stone Weight (LeetCode #1046)

- **Difficulty:** Easy
- **Reference:** [LeetCode 1046 — Last Stone Weight](https://leetcode.com/problems/last-stone-weight/)

---

## Problem Statement

Given an array of positive integers `stones` representing stone weights, repeatedly smash the **two heaviest stones** `y` and `x` (`x <= y`):
- If `x == y`, both stones are destroyed.
- If `x != y`, stone `x` is destroyed and stone `y` has new weight `y - x`.

Return the weight of the last remaining stone, or `0` if no stones remain.

---

## Pattern Recognition & Intuition

- Every step asks for the **two largest current elements**, removes them, and possibly inserts a new value (`y - x`).
- Re-sorting the array each round costs $O(n^2 \log n)$, whereas a **Max-Heap** performs each extract/insert in $O(\log n)$.

---

## Step-by-Step Trace (`stones = [2, 7, 4, 1, 8, 1]`)

1. Pop `8` and `7` -> difference `1` -> push `1`. Heap: `{4, 2, 1, 1, 1}`.
2. Pop `4` and `2` -> difference `2` -> push `2`. Heap: `{2, 1, 1, 1}`.
3. Pop `2` and `1` -> difference `1` -> push `1`. Heap: `{1, 1, 1}`.
4. Pop `1` and `1` -> equal -> destroy both. Heap: `{1}`.
5. One stone left -> return `1`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ (at most $n - 1$ smash rounds, each doing $O(\log n)$ heap ops).
- **Space Complexity:** $O(n)$ for the Max-Heap.

---

## Implementations

- **Standard C++:** [02-last-stone-weight.cpp](02-last-stone-weight.cpp)
- **Pure Raw-Array C++:** [02-last-stone-weight-array.cpp](02-last-stone-weight-array.cpp)
