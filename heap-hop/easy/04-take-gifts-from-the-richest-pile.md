# 04. Take Gifts From the Richest Pile (LeetCode #2558)

- **Difficulty:** Easy
- **Reference:** [LeetCode 2558 — Take Gifts From the Richest Pile](https://leetcode.com/problems/take-gifts-from-the-richest-pile/)

---

## Problem Statement

Given an integer array `gifts` representing the number of gifts in each pile, and an integer `k`, repeat the following operation `k` times:
1. Pick the pile with the **maximum** number of gifts.
2. Leave behind `floor(sqrt(gifts))` gifts in that pile and take the rest.

Return the total number of gifts remaining across all piles after `k` seconds.

---

## Pattern Recognition & Intuition

- Every second modifies the **single largest element** in the collection and puts the reduced value back.
- A **Max-Heap** supports `extractMax()` and `insert(floor(sqrt(x)))` in $O(\log n)$ per second, avoiding an $O(n)$ linear scan each round.
- Use `long long` for the final sum because the total across all piles can exceed 32-bit `int`.

---

## Step-by-Step Trace (`gifts = [25, 64, 9, 4, 100]`, `k = 4`)

1. Sec 1: pop `100` -> push `10`. Heap: `{64, 25, 10, 9, 4}`.
2. Sec 2: pop `64` -> push `8`. Heap: `{25, 10, 9, 8, 4}`.
3. Sec 3: pop `25` -> push `5`. Heap: `{10, 9, 8, 5, 4}`.
4. Sec 4: pop `10` -> push `3`. Heap: `{9, 8, 5, 4, 3}`.
5. Sum = `9 + 8 + 5 + 4 + 3 = 29`.

---

## Time & Space Complexity

- **Time Complexity:** $O((n + k) \log n)$.
- **Space Complexity:** $O(n)$ for the Max-Heap.

---

## Implementations

- **Standard C++:** [04-take-gifts-from-the-richest-pile.cpp](04-take-gifts-from-the-richest-pile.cpp)
- **Pure Raw-Array C++:** [04-take-gifts-from-the-richest-pile-array.cpp](04-take-gifts-from-the-richest-pile-array.cpp)
