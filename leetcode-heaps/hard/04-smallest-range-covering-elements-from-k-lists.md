# 04. Smallest Range Covering Elements from K Lists (LeetCode #632)

- **Difficulty:** Hard
- **Reference:** [LeetCode 632 — Smallest Range Covering Elements from K Lists](https://leetcode.com/problems/smallest-range-covering-elements-from-k-lists/)

---

## Problem Statement

Given `k` sorted integer lists `nums`, find the smallest interval `[a, b]` that includes at least one number from each of the `k` lists. An interval `[a, b]` is smaller than `[c, d]` if `b - a < d - c`, or `b - a == d - c` and `a < c`.

---

## Pattern Recognition & Intuition

- **K-Way Min-Heap + Running Maximum:** Maintain exactly **one active element from each of the `k` lists** inside a Min-Heap, while tracking `currMax` across those `k` elements.
- The current active window `[heap.getMin().val, currMax]` is guaranteed to cover all `k` lists.
- To shrink the window, the **only** move that can improve it is advancing the list that holds the current minimum! Pop that minimum, push the next element from its list, update `currMax`, and stop as soon as any list runs out.

---

## Step-by-Step Trace (`[[4, 10, 15, 24, 26], [0, 9, 12, 20], [5, 18, 22, 30]]`)

1. Initial frontier `{0, 4, 5}` -> range `[0, 5]` (len 5).
2. Advance `0 -> 9`: `{4, 5, 9}` -> range `[4, 9]` (len 5).
3. Advance `4 -> 10`, `5 -> 18`, `9 -> 12`, `10 -> 15`, `12 -> 20`, `15 -> 24`, `18 -> 22`:
   - At `{20, 22, 24}` -> range **`[20, 24]`** (len 4) — optimal!
4. Advance `20`: list 1 exhausted -> stop.

---

## Time & Space Complexity

- **Time Complexity:** $O(N \log k)$ where $N$ is total elements across all `k` lists.
- **Space Complexity:** $O(k)$ for the Min-Heap.

---

## Implementations

- **Standard C++:** [04-smallest-range-covering-elements-from-k-lists.cpp](04-smallest-range-covering-elements-from-k-lists.cpp)
- **Pure Raw-Array C++:** [04-smallest-range-covering-elements-from-k-lists-array.cpp](04-smallest-range-covering-elements-from-k-lists-array.cpp)
