# 02. Top K Frequent Elements (LeetCode #347)

- **Difficulty:** Medium
- **Reference:** [LeetCode 347 — Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/)

---

## Problem Statement

Given an integer array `nums` and an integer `k`, return the `k` most frequent elements in any order.

---

## Pattern Recognition & Intuition

- **Two-Stage Pattern (Count + Top-K Min-Heap):**
  1. Count the frequency of every distinct value `(val, freq)`.
  2. Stream `(val, freq)` pairs through a **Min-Heap keyed by `freq`** of size at most `k`. Whenever `size > k`, evict the least frequent entry.
- The `k` remaining entries in the Min-Heap are the `k` most frequent elements.

---

## Step-by-Step Trace (`nums = [1, 1, 1, 2, 2, 3]`, `k = 2`)

1. Frequencies: `(1, 3)`, `(2, 2)`, `(3, 1)`.
2. Push `(1, 3)` -> heap `{(1, 3)}`.
3. Push `(2, 2)` -> heap `{(2, 2), (1, 3)}`.
4. Push `(3, 1)` -> size 3 > 2 -> pop `(3, 1)` -> heap `{(2, 2), (1, 3)}`.
5. Output: `[2, 1]` (or `[1, 2]`).

---

## Time & Space Complexity

- **Time Complexity:** $O(n + u \log k)$ where $u$ is the number of unique values ($u \le n$).
- **Space Complexity:** $O(u + k)$ for frequency counts and the Min-Heap.

---

## Implementations

- **Standard C++:** [02-top-k-frequent-elements.cpp](02-top-k-frequent-elements.cpp)
- **Pure Raw-Array C++:** [02-top-k-frequent-elements-array.cpp](02-top-k-frequent-elements-array.cpp)
