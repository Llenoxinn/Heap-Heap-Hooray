# 02. Top K Frequent Elements (LeetCode #347)

- **Difficulty:** Medium
- **Pattern:** Frequency Count + Opposite-Heap Top-K (Min-Heap of Size $k$)
- **Reference:** [LeetCode 347 — Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/)

---

## 1. Problem Statement

Given an integer array `nums` and an integer `k`, return the **`k` most frequent elements**. You may return the answer in any order.

**Example:**
- `nums = [1, 1, 1, 2, 2, 3]`, `k = 2` -> frequencies are `1: 3, 2: 2, 3: 1` -> top 2 are **`[1, 2]`** (or `[2, 1]`).

---

## 2. How to Approach This Problem (Mental Model)

### Break It Into Two Clean Stages
Whenever a prompt says **"Top K Most Frequent..."**, mentally split it into two independent sub-problems:
1. **Stage 1 (Count):** Collapse the raw array into unique `(val, freq)` pairs.
2. **Stage 2 (Top-K Selection):** Now you just have a list of `u` unique items, each with a score (`freq`), and you want the **`k` items with the largest `freq`**! That is literally **LC #215 (Kth Largest)** on `freq`!

### Why Heap Beats Sorting All Unique Items
Sorting all `u` unique `(val, freq)` pairs takes $O(u \log u)$. Feeding them through a **Min-Heap of size `k`** takes only **$O(u \log k)$** time and **$O(k)$** heap space!

### Min-Heap vs. Max-Heap Decision Rule
- We want the `k` **highest** frequencies -> use the **Opposite Heap**: a **Min-Heap of size `k`** ordered by `freq`.
- Whenever `heap.getSize() > k`, `extractMin()` kicks out the *least frequent* element currently in the heap.
- At the end, the `k` survivors inside the heap are guaranteed to be the `k` most frequent elements!

### Step-by-Step Algorithm (Plain English)
1. Count occurrences of each distinct value in `nums` (using `unordered_map<int, int>` in standard C++, or a raw `FreqItem table[MAX]` lookup array in raw-array C++).
2. Create an empty `MinHeap` storing `FreqItem { val, freq }` compared by `freq`.
3. For every `(val, freq)` entry:
   - `heap.insert({val, freq})`
   - If `heap.getSize() > k`, call `heap.extractMin()`.
4. Drain the heap and collect `item.val` into the result array.

### Key Invariants & Edge Cases
- **All elements identical (`[7, 7, 7]`, `k = 1`):** Only 1 unique entry `(7, 3)` enters the heap -> returns `[7]`.
- **`k` equals number of unique elements:** Nothing is evicted; all unique values are returned.
- **Output order:** LeetCode allows any order, so draining the Min-Heap directly is valid.

---

## 3. Detailed Step-by-Step Trace

Input: `nums = [1, 1, 1, 2, 2, 3]`, `k = 2`

**Stage 1 — Frequency Table:** `(1, freq=3)`, `(2, freq=2)`, `(3, freq=1)`

**Stage 2 — Min-Heap of Size `k = 2` (ordered by `freq`):**

| Step | Entry `(val, freq)` | Action | Evicted? | Min-Heap (by `freq`) |
| :---: | :---: | :--- | :---: | :--- |
| 1 | `(1, 3)` | Insert (size 1 <= 2) | — | `(1, 3)` |
| 2 | `(2, 2)` | Insert (size 2 <= 2) | — | `(2, 2), (1, 3)` |
| 3 | `(3, 1)` | Insert (size 3 > 2) | Pop `(3, 1)` | `(2, 2), (1, 3)` |

Drain remaining elements -> **`[2, 1]`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(n + u \log k)$ (standard C++ with hash map), where $u \le n$ is the number of unique values.
  - Counting takes $O(n)$ average.
  - Streaming `u` unique entries through a size-`k` heap takes $O(u \log k)$.
- **Space Complexity:** $O(u + k)$ for the frequency table and Min-Heap.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #451 — Sort Characters By Frequency** (count + Max-Heap to emit highest frequency first)
- **LC #692 — Top K Frequent Words** (same pattern + tie-breaker on alphabetical order)
- **LC #215 — Kth Largest Element in an Array** (the underlying Stage 2 Top-K engine)

---

## 6. Implementations

- **Standard C++:** [02-top-k-frequent-elements.cpp](02-top-k-frequent-elements.cpp) — `unordered_map` frequency table + custom `MinHeap` of `FreqItem`.
- **Pure Raw-Array C++:** [02-top-k-frequent-elements-array.cpp](02-top-k-frequent-elements-array.cpp) — zero STL containers; replaces `unordered_map` with a linear-scan `FreqItem table[MAX]` and uses a raw-array `MinHeap`.
