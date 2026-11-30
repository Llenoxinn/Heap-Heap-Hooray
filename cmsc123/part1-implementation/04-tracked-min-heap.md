# Part 1 — 04. `TrackedMinHeap` — Maintaining `maxVal` & `sum` Invariants

- **Exam Part:** Part 1 — Implementation (Extra Cached Invariants)
- **Exam Parallel:** Direct Heap analogue of *Exam 1D (keeping a `mid` pointer updated after every `insert`)*
- **Constraints:** `getMin()`, `getMax()`, and `getSum()` must ALL run in **$O(1)$ time**; `insert(x)` and `extractMin()` must keep `maxVal` and `sum` accurate after every operation!

---

## 1. Problem Statement

Augment a 1-indexed array-based `MinHeap` so that in addition to `getMin()` in $O(1)$, it also supports:
- `getMax()` in **$O(1)$ time**
- `getSum()` in **$O(1)$ time**

Keep the cached `maxVal` and `sum` fields updated after every `insert(int x)` and `extractMin()`.

---

## 2. How to Approach This Problem (Exam Mental Model)

### Why This Is a Classic Exam Question
Just like Exam 1D asks you to maintain an extra `mid` pointer on a linked list, professors love asking you to **augment a Min-Heap with extra cached fields** (`sum`, `maxVal`, `count`) and checking whether you handle **all edge cases** when elements are added or removed!

### Analyzing Each Cached Field
1. **`sum`:**
   - Start at `0`.
   - On `insert(x)`: `sum += x` ($O(1)$).
   - On `extractMin()` returning `minVal`: `sum -= minVal` ($O(1)$).
2. **`maxVal`:**
   - On `insert(x)`: if `size == 1` (was empty) or `x > maxVal`, set `maxVal = x` ($O(1)$).
   - On `extractMin()` returning `minVal`:
     - **Subtle Question:** Could `extractMin()` ever remove `maxVal`?!
     - **YES!!** When can the **minimum** ALSO be the **maximum**?
       1. When the heap had **only 1 element** (`size` becomes `0`) -> `maxVal` is reset.
       2. When **all elements in the heap were equal** (e.g., `[5, 5, 5]`) -> `minVal == maxVal`, and the remaining elements are still `5`, so `maxVal` is *still* `5`!
     - Wait: can `minVal == maxVal` EVER happen when there is a *smaller* element left? **NO!** Because `minVal` is the smallest element in the entire heap, if `minVal == maxVal`, then EVERY element in the heap equals `minVal`! So if `size > 0`, `maxVal` stays valid automatically in **$O(1)$**!
     - *(Note: If you also added `decreaseKey(i, newVal)`, decreasing the current `maxVal` COULD lower the maximum, which would require rescanning only the **leaves** `items[size/2 + 1 .. size]` in $O(n)$ since the maximum in a Min-Heap always lives in a leaf! Mentioning that fact on an exam earns instant bonus respect!)*

### Key Invariants & Edge Cases
- **Empty heap (`size == 0`):** `sum = 0`; `getMax()` and `getMin()` return `-1` (sentinel).
- **Single element inserted then extracted:** `size` goes `0 -> 1 -> 0`, `sum` goes `0 -> x -> 0`.
- **Negative numbers:** Initialize `maxVal = x` whenever `size == 0` (before incrementing), NEVER initialize `maxVal = 0` or negative heaps will wrongly report `0` as max!

---

## 3. Detailed Step-by-Step Trace

| Operation | `items[1..size]` | `getMin()` | `getMax()` | `getSum()` |
| :--- | :--- | :---: | :---: | :---: |
| `insert(-10)` | `[-10]` | `-10` | `-10` | `-10` |
| `insert(-25)` | `[-25, -10]` | `-25` | `-10` | `-35` |
| `insert(-5)` | `[-25, -10, -5]` | `-25` | `-5` | `-40` |
| `extractMin()` -> `-25` | `[-10, -5]` | `-10` | `-5` | `-15` |
| `extractMin()` -> `-10` | `[-5]` | `-5` | `-5` | `-5` |
| `extractMin()` -> `-5` | `[]` | `-1` (empty) | `-1` (empty) | `0` |

---

## 4. Time & Space Complexity (Exam Answer Format)

- **`getMin()`, `getMax()`, `getSum()`:** **$O(1)$** — direct field reads.
- **`insert(x)`:** **$O(\log n)$** — standard percolate up + $O(1)$ updates to `sum` and `maxVal`.
- **`extractMin()`:** **$O(\log n)$** — standard percolate down + $O(1)$ update to `sum` (and `maxVal` remains invariant whenever `size > 0`).
- **Space Complexity:** **$O(1)$ extra space** (just two extra scalar fields: `maxVal` and `sum`).

---

## 5. Implementation

- **Pure Raw-Array C++:** [04-tracked-min-heap.cpp](04-tracked-min-heap.cpp)
