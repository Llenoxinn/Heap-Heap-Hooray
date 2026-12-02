# 04. Kth Largest Element in an Array — Black-Box ADT (LC #215)

- **LeetCode Problem:** LC #215
- **Difficulty:** Medium
- **Pattern:** Opposite-Heap Bounded Size $K$ (Black-Box ADT)
- **ADT Header:** [`heap_adt.hpp`](../heap_adt.hpp)
- **Reference:** [LeetCode 215 — Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/)

---

## Problem Statement

Given an integer array `nums` and an integer `k`, return the `k`-th **largest** element in the array (in sorted order, not the `k`-th distinct element).

### Examples

- `nums = [3, 2, 1, 5, 6, 4], k = 2` -> `5`
- `nums = [3, 2, 3, 1, 2, 4, 5, 5, 6], k = 4` -> `4`

---

## Black-Box ADT Contract Used

`findKthLargest<MinHeapADT>` depends strictly on the public `MinHeapADT` contract from [`heap_adt.hpp`](../heap_adt.hpp):

| Method | Purpose in Solution | Complexity (`BinaryHeap`) | Complexity (`DaryHeap`, $d=4$) |
| :--- | :--- | :---: | :---: |
| `push(int val)` | Insert candidate element into bounded heap | $O(\log_2 k)$ | $O(\log_4 k)$ |
| `pop()` | Evict smallest among current top `k` | $O(\log_2 k)$ | $O(4 \log_4 k)$ |
| `top()` | Compare new element against current threshold in $O(1)$ | **$O(1)$** | **$O(1)$** |
| `getSize()` | Fill up to capacity `k` first | $O(1)$ | $O(1)$ |

---

## Step-by-Step Thinking Process

1. **Spot the Trigger:** *"K-th largest"* in an unsorted array -> **Opposite Heap (Min-Heap) of fixed size `k`**.
2. **Design:** Rather than sorting all `n` elements in $O(n \log n)$ and $O(n)$ heap memory, cap `MinHeapADT` at size `k` so only the `k` largest values survive.
3. **Algorithm Blueprint:**
   - For each `x` in `nums`:
     - If `heap.getSize() < k`, `heap.push(x)`.
     - Else if `x > heap.top()`, `heap.pop()` then `heap.push(x)`.
   - Return `heap.top()`.

---

## Step-by-Step Dry-Run Trace

Input: `nums = [3, 2, 1, 5, 6, 4]`, `k = 2`

| Element `x` | `getSize() < 2` or `x > top()`? | Action | Top 2 in Min-Heap | `top()` |
| :---: | :---: | :--- | :--- | :---: |
| `3` | Yes (`size = 0 < 2`) | `push(3)` | `[3]` | `3` |
| `2` | Yes (`size = 1 < 2`) | `push(2)` | `[2, 3]` | `2` |
| `1` | `1 > 2` (No) | Ignore | `[2, 3]` | `2` |
| `5` | `5 > 2` (Yes) | `pop(2)`, `push(5)` | `[3, 5]` | `3` |
| `6` | `6 > 3` (Yes) | `pop(3)`, `push(6)` | `[5, 6]` | `5` |
| `4` | `4 > 5` (No) | Ignore | `[5, 6]` | **`5`** |

Return **`5`**.

---

## `BinaryHeap` (2-ary) vs. `DaryHeap` (4-ary) Trade-Offs

| Metric | `BinaryMinHeap<int>` ($d=2$) | `DaryMinHeap<int>` ($d=4$) |
| :--- | :--- | :--- |
| **Time Complexity** | $O(n \log_2 k)$ | $O(n \log_4 k)$ |
| **Space Complexity** | $O(k)$ | $O(k)$ |
| **Short-Circuit Behavior** | Checking `val > top()` avoids heap work whenever `val` isn't top-`k` | Same $O(1)$ rejection path |

---

## Edge Cases

- **`k = 1`:** Heap holds single element = overall maximum.
- **`k = n`:** Heap accepts every element; `top()` is the overall minimum.
- **Negative elements & duplicates (`[3, 2, 3, 1, 2, 4, 5, 5, 6], k = 4`):** Strict `val > top()` preserves duplicates properly when `k`-th largest ties occur.

---

## Implementation

- **Black-Box ADT C++:** [04-kth-largest-element-in-an-array.cpp](04-kth-largest-element-in-an-array.cpp) — tests `BinaryMinHeap<int>` and `DaryMinHeap<int>`.
