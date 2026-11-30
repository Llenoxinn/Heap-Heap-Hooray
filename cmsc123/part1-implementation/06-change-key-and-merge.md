# Part 1 — 06. `changeKey(int i, int newVal)` & `mergeHeaps(MinHeap& other)`

- **Exam Part:** Part 1 — Implementation (Bidirectional Key Update + $O(n + m)$ Merge)
- **Constraints:** `changeKey` in **$O(\log n)$**, `mergeHeaps` in **$O(n + m)$** (not $O(m \log(n + m))$!), **$O(1)$ extra space**

---

## 1. Problem Statement

1. Implement `bool MinHeap::changeKey(int i, int newVal)` that replaces `items[i]` with `newVal` (which may be **smaller OR larger** than the old value) and restores the Min-Heap property in **$O(\log n)$**.
2. Implement `bool MinHeap::mergeHeaps(MinHeap& other)` that merges all elements of `other` into `*this` in **$O(n + m)$ time** (assuming `size + other.size < MAX`).

---

## 2. How to Approach This Problem (Exam Mental Model)

### Twist 1: `changeKey(i, newVal)` (Why Both Directions Matter)
In `Heap-Implementation-OPTIMIZED.cpp`, you wrote `decreaseKey(i, newVal)`, which ONLY calls `heapifyUp(i)` because `newVal < oldVal`.
- When the professor generalizes it to `changeKey(i, newVal)`:
  - If `newVal < oldVal` -> the node got **smaller**, so it may violate its parent -> **`heapifyUp(i)`**.
  - If `newVal > oldVal` -> the node got **larger**, so it may violate its children -> **`minHeapify(i)`** (percolate down).
  - If `newVal == oldVal` -> no percolation needed!

### Twist 2: `mergeHeaps(other)` in $O(n + m)$ (Don't Loop `insert()`!)
- **Naive approach:** Loop `for j = 1..other.size: insert(other.items[j])`. That costs $O(m \log(n + m))$ — **too slow** if the exam requires linear time $O(n + m)$!
- **Optimal $O(n + m)$ approach:**
  1. Simply **append** all `other.items[1..other.size]` straight onto the end of `this->items` (`size` becomes `n + m`) in $O(m)$.
  2. Run **Floyd's bottom-up `minHeapify`** from `i = size / 2` down to `1` in **$O(n + m)$**!

---

## 3. Detailed Step-by-Step Trace

### `changeKey` Trace
Heap: `[5, 10, 15, 20, 50]`
1. `changeKey(4, 2)` (`20 -> 2`, smaller): `heapifyUp(4)` -> `2` climbs past `10` and `5` -> **`[2, 5, 15, 10, 50]`**.
2. `changeKey(1, 30)` (`2 -> 30`, larger): `minHeapify(1)` -> `30` sinks past `5` and `10` -> **`[5, 10, 15, 30, 50]`**.

### `mergeHeaps` Trace
`h1 = [5, 10, 15]` (`n = 3`), `h2 = [2, 8, 12]` (`m = 3`)
1. Append `h2` to `h1` -> `[5, 10, 15, 2, 8, 12]` (`size = 6`).
2. Bottom-up `minHeapify` from `i = 3` down to `1`:
   - `i = 3` (`15`, child `12`) -> `[5, 10, 12, 2, 8, 15]`
   - `i = 2` (`10`, children `2, 8`) -> `[5, 2, 12, 10, 8, 15]`
   - `i = 1` (`5`, children `2, 12`) -> **`[2, 5, 12, 10, 8, 15]`** (valid Min-Heap!).

---

## 4. Time & Space Complexity (Exam Answer Format)

- **`changeKey` Time:** **$O(\log n)$** — runs at most one upward or downward traversal of height $\lfloor \log_2 n \rfloor$.
- **`mergeHeaps` Time:** **$O(n + m)$** — $O(m)$ array append + $O(n + m)$ Floyd's bottom-up heapify.
- **Space Complexity:** **$O(1)$ auxiliary space**.

---

## 5. Implementation

- **Pure Raw-Array C++:** [06-change-key-and-merge.cpp](06-change-key-and-merge.cpp)
