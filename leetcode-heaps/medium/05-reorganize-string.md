# 05. Reorganize String (LeetCode #767)

- **Difficulty:** Medium
- **Reference:** [LeetCode 767 — Reorganize String](https://leetcode.com/problems/reorganize-string/)

---

## Problem Statement

Given a string `s` of lowercase English letters, rearrange its characters so that **no two adjacent characters are the same**. Return any valid rearrangement, or `""` if impossible.

---

## Pattern Recognition & Intuition

- **Greedy Max-Heap with 1-Step Holdback:** Always place the remaining character with the **highest frequency** that is different from the character just placed.
- Hold the previously placed character `(prevChar, prevCount)` outside the heap for one step. On the next iteration, pop the new top character, append it, then push `prev` back into the heap if `prevCount > 0`.
- If the heap empties while `prevCount > 0`, no valid arrangement exists — return `""`.

---

## Step-by-Step Trace (`s = "aab"`)

1. Counts: `a: 2, b: 1`. Heap: `{(a, 2), (b, 1)}`, `prev = none`.
2. Pop `(a, 2)` -> append `'a'`, `prev = (a, 1)`.
3. Pop `(b, 1)` -> append `'b'`, push `(a, 1)` back, `prev = none`.
4. Pop `(a, 1)` -> append `'a'`, `prev = none`.
5. Result: `"aba"`.

---

## Time & Space Complexity

- **Time Complexity:** $O(n \log 26) = O(n)$.
- **Space Complexity:** $O(1)$ auxiliary (heap holds at most 26 letters).

---

## Implementations

- **Standard C++:** [05-reorganize-string.cpp](05-reorganize-string.cpp)
- **Pure Raw-Array C++:** [05-reorganize-string-array.cpp](05-reorganize-string-array.cpp)
