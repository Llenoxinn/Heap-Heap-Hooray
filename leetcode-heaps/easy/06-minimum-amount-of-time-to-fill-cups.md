# 06. Minimum Amount of Time to Fill Cups (LeetCode #2335)

- **Difficulty:** Easy
- **Reference:** [LeetCode 2335 — Minimum Amount of Time to Fill Cups](https://leetcode.com/problems/minimum-amount-of-time-to-fill-cups/)

---

## Problem Statement

You have a water dispenser that can dispense cold, warm, and hot water. Every second, you can either fill **2 cups with different types** of water, or **1 cup of any type**. Given an array `amount` of length 3 (`[cold, warm, hot]`), return the minimum number of seconds needed to fill all cups.

---

## Pattern Recognition & Intuition

- **Greedy Max-Heap Pairing:** To minimize total seconds, always pair the **two largest remaining demands** so you avoid getting stuck filling one single type at the end.
- Push all positive counts into a **Max-Heap**. Each second:
  - Pop the largest `a` (and second largest `b` if the heap is non-empty).
  - Decrement each by `1`, push back any that remain `> 0`, and increment `seconds`.

---

## Step-by-Step Trace (`amount = [5, 4, 4]`)

1. Sec 1: `{5, 4, 4}` -> pair `5, 4` -> `{4, 4, 3}`.
2. Sec 2: `{4, 4, 3}` -> pair `4, 4` -> `{3, 3, 3}`.
3. Sec 3: `{3, 3, 3}` -> pair `3, 3` -> `{3, 2, 2}`.
4. Sec 4: `{3, 2, 2}` -> pair `3, 2` -> `{2, 2, 1}`.
5. Sec 5: `{2, 2, 1}` -> pair `2, 2` -> `{1, 1, 1}`.
6. Sec 6: `{1, 1, 1}` -> pair `1, 1` -> `{1}`.
7. Sec 7: `{1}` -> fill `1` -> `{}` -> Total = `7`.

---

## Time & Space Complexity

- **Time Complexity:** $O(S \log 3) = O(S)$ where $S$ is the total number of cups.
- **Space Complexity:** $O(1)$ (heap holds at most 3 elements).

---

## Implementations

- **Standard C++:** [06-minimum-amount-of-time-to-fill-cups.cpp](06-minimum-amount-of-time-to-fill-cups.cpp)
- **Pure Raw-Array C++:** [06-minimum-amount-of-time-to-fill-cups-array.cpp](06-minimum-amount-of-time-to-fill-cups-array.cpp)
