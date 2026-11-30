# Part 2 — 02. Non-Destructive K-th Smallest Using Only Heap ADT

- **Exam Part:** Part 2 — Application (Preserving an ADT While Querying It)
- **Allowed Operations ONLY:** `insert(x)`, `getMin()`, `extractMin()`, `isEmpty()`, `getSize()`

---

## 1. Problem Statement

Write `int kthSmallestPreserve(MinHeap& h, int k)` that returns the **`k`-th smallest** element (`1 <= k <= h.getSize()`) in `MinHeap h` **without permanently modifying `h`** — when the function returns, `h` must still contain all of its original elements! You may ONLY use `MinHeap` ADT operations.

---

## 2. How to Approach This Problem (Exam Mental Model)

### Why This Pattern Appears Constantly in CMSC 123
In Stack/Queue/Heap ADT exam questions, calling `pop()` or `extractMin()` **destroys** the element!
- To inspect the `k`-th smallest element without losing the first `k` elements:
  1. Pop `k` elements from `h`, saving each one in an auxiliary `MinHeap backup`.
  2. The `k`-th popped element is your `answer`!
  3. Drain `backup` back into `h` via `h.insert(backup.extractMin())`!
- Notice we **do NOT** need to drain all `n` elements — only **`k`** elements ever leave `h` and return to `h`! That makes the complexity **$O(k \log n)$** instead of $O(n \log n)$!

### Edge Cases
- `k < 1` or `k > h.getSize()`: return `-1` immediately without touching `h`.
- `k == 1`: we can even return `h.getMin()` directly in $O(1)$!

---

## 3. Detailed Step-by-Step Trace

Input `h` contains `{12, 3, 7, 19, 5}`, `k = 3`:

| Step | Action | `val` | `backup` Contents | `h.getSize()` |
| :---: | :--- | :---: | :--- | :---: |
| Pop 1 | `h.extractMin()` -> `backup.insert(3)` | `3` | `{3}` | `4` |
| Pop 2 | `h.extractMin()` -> `backup.insert(5)` | `5` | `{3, 5}` | `3` |
| Pop 3 | `h.extractMin()` -> `backup.insert(7)` | **`7`** (`ans`) | `{3, 5, 7}` | `2` |
| Restore | Drain `backup` (`3, 5, 7`) back into `h` | — | `{}` | **`5`** (all restored!) |

Returns **`7`**, and `h` still holds all 5 elements `{3, 5, 7, 12, 19}`!

---

## 4. Time & Space Complexity (Exam Answer Format)

- **Time Complexity:** **$O(k \log n)$**
  - Popping `k` elements from `h` (size $\le n$): $O(k \log n)$.
  - Inserting `k` elements into `backup` (size $\le k$): $O(k \log k)$.
  - Restoring `k` elements from `backup` back into `h`: $O(k \log k + k \log n) = O(k \log n)$.
- **Space Complexity:** **$O(k)$** for the auxiliary `backup` heap.

---

## 5. Implementation

- **Pure ADT C++:** [02-kth-smallest-non-destructive.cpp](02-kth-smallest-non-destructive.cpp)
