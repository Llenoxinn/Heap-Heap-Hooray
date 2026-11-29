# 03. Relative Ranks (LeetCode #506)

- **Difficulty:** Easy
- **Reference:** [LeetCode 506 — Relative Ranks](https://leetcode.com/problems/relative-ranks/)

---

## Problem Statement

Given an integer array `score` of unique athlete scores, return an array `answer` where `answer[i]` is the rank of the `i`-th athlete:
- 1st place: `"Gold Medal"`
- 2nd place: `"Silver Medal"`
- 3rd place: `"Bronze Medal"`
- 4th place and beyond: the rank number as a string (`"4"`, `"5"`, ...).

---

## Pattern Recognition & Intuition

- We need to process athletes from **highest score to lowest score** while remembering each athlete's **original index**.
- Push `(score[i], i)` into a **Max-Heap** keyed by `score`.
- Pop items one by one with `rank = 1, 2, ..., n` and place the corresponding medal or rank directly into `answer[item.index]`.

---

## Step-by-Step Trace (`score = [10, 3, 8, 9, 4]`)

1. Heap pops `(10, 0)` -> `answer[0] = "Gold Medal"` (rank 1).
2. Heap pops `(9, 3)` -> `answer[3] = "Silver Medal"` (rank 2).
3. Heap pops `(8, 2)` -> `answer[2] = "Bronze Medal"` (rank 3).
4. Heap pops `(4, 4)` -> `answer[4] = "4"` (rank 4).
5. Heap pops `(3, 1)` -> `answer[1] = "5"` (rank 5).

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ for $n$ insertions and $n$ extractions.
- **Space Complexity:** $O(n)$ for the Max-Heap and output array.

---

## Implementations

- **Standard C++:** [03-relative-ranks.cpp](03-relative-ranks.cpp)
- **Pure Raw-Array C++:** [03-relative-ranks-array.cpp](03-relative-ranks-array.cpp)
