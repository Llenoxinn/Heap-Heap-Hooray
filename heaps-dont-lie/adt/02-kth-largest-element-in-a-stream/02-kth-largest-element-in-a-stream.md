# 02. Kth Largest Element in a Stream — Black-Box ADT (LC #703)

- **LeetCode Problem:** LC #703
- **Difficulty:** Easy
- **Pattern:** Fixed-Size $K$ Min-Heap Stream (Black-Box ADT)
- **ADT Header:** [`heap_adt.hpp`](../heap_adt.hpp)
- **Reference:** [LeetCode 703 — Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/)

---

## Problem Statement

Design a class to find the `k`-th largest element in a stream. Note that it is the `k`-th largest element in the **sorted order**, not the `k`-th distinct element.

Implement `KthLargestStream(int k, vector<int> nums)` and `int add(int val)`, which appends `val` to the stream and returns the current `k`-th largest element.

### Examples

- `k = 3, nums = [4, 5, 8, 2]`
  - `add(3)` -> `4`
  - `add(5)` -> `5`
  - `add(10)` -> `5`
  - `add(9)` -> `8`
  - `add(4)` -> `8`

---

## Black-Box ADT Contract Used

`KthLargestStream<MinHeapADT>` maintains an internal `MinHeapADT` via strictly public operations from [`heap_adt.hpp`](../heap_adt.hpp):

| Method | Purpose in Solution | Complexity (`BinaryHeap`) | Complexity (`DaryHeap`, $d=4$) |
| :--- | :--- | :---: | :---: |
| `push(int val)` | Admit candidate into the top-`k` window | $O(\log_2 k)$ | $O(\log_4 k)$ |
| `pop()` | Evict smallest element when `getSize() > k` | $O(\log_2 k)$ | $O(4 \log_4 k)$ |
| `top()` | Peek the `k`-th largest element without removing it | **$O(1)$** | **$O(1)$** |
| `getSize()` | Enforce the size cap (`<= k`) | $O(1)$ | $O(1)$ |

---

## Step-by-Step Thinking Process

1. **Spot the Trigger:** Continuous stream queries asking for the **`k`-th largest** element -> maintain an **opposite heap (Min-Heap) of bounded size `k`**.
2. **Design:** Keep the top `k` largest elements seen so far inside `MinHeapADT`. The *smallest* of those `k` elements sits at `top()`, which is by definition the `k`-th largest overall!
3. **Algorithm Blueprint:**
   - On construction: store `k` and call `add(nums[i])` for every initial value.
   - Inside `add(int val)`:
     - If `heap.getSize() < k`: `heap.push(val)`.
     - Else if `val > heap.top()`: `heap.pop()`, `heap.push(val)`.
     - Return `heap.top()`.

---

## Step-by-Step Dry-Run Trace

`k = 3`, initial `nums = [4, 5, 8, 2]` -> after init, top 3 in Min-Heap are `[4, 5, 8]` (`top() = 4`).

| Call | `val > top()`? | Action | Top 3 in Min-Heap | Returned `top()` |
| :--- | :---: | :--- | :--- | :---: |
| `add(3)` | `3 > 4` (No) | Ignore | `[4, 5, 8]` | **`4`** |
| `add(5)` | `5 > 4` (Yes) | `pop(4)`, `push(5)` | `[5, 5, 8]` | **`5`** |
| `add(10)` | `10 > 5` (Yes) | `pop(5)`, `push(10)` | `[5, 8, 10]` | **`5`** |
| `add(9)` | `9 > 5` (Yes) | `pop(5)`, `push(9)` | `[8, 9, 10]` | **`8`** |
| `add(4)` | `4 > 8` (No) | Ignore | `[8, 9, 10]` | **`8`** |

---

## `BinaryHeap` (2-ary) vs. `DaryHeap` (4-ary) Trade-Offs

| Metric | `BinaryMinHeap<int>` (1-indexed, $d=2$) | `DaryMinHeap<int>` (0-indexed, $d=4$) |
| :--- | :--- | :--- |
| **`add` when ignored (`val <= top`)** | $O(1)$ (neither does any heap mutation!) | $O(1)$ (identical fast path!) |
| **`add` when admitted (`val > top`)** | 1 `pop` + 1 `push` in $O(\log_2 k)$ | 1 `pop` + 1 `push` in $O(\log_4 k)$ |
| **Memory Layout** | Sentinel slot at index `0` | Tight 0-indexed contiguous buffer |

---

## Edge Cases

- **Empty initial array (`nums = []`, `k = 1`):** `heap.getSize() < k` admits the very first `add(val)` safely without calling `top()` on an empty heap.
- **Negative numbers (`[-3, -2, -4]`):** `val > heap.top()` compares signed values cleanly without relying on a non-negative sentinel.
- **`nums.size() < k` initially:** Bounded check `getSize() < k` lets the heap grow to `k` across early `add` calls.

---

## Implementation

- **Black-Box ADT C++:** [02-kth-largest-element-in-a-stream.cpp](02-kth-largest-element-in-a-stream.cpp) — tests `KthLargestStream<BinaryMinHeap<int>>` and `KthLargestStream<DaryMinHeap<int>>`.
