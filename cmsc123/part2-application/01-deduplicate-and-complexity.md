# Part 2 — 01. Remove Duplicates Using Only Heap ADT + Complexity Analysis

- **Exam Part:** Part 2 — Application (Pure ADT Operations + Underlying-Structure Complexity Comparison)
- **Exam Parallel:** Direct Heap analogue of *Exam 2C (`isSorted(list l)` + "What is the time complexity if implemented using an array, vector, and linked-list? Explain in full.")*
- **Allowed Operations ONLY:** `insert(x)`, `getMin()`, `extractMin()`, `isEmpty()`, `getSize()`

---

## 1. Problem Statement

1. Write `void removeDuplicates(MinHeap& h)` using **ONLY** the public `MinHeap` ADT operations (you may use an auxiliary `MinHeap`). After the function finishes, `h` must contain every unique element from the original heap with **no duplicates**.
2. **Complexity Question (Exam 2C style):** What is the time complexity of your solution if the Priority Queue ADT were implemented using:
   - **(a) a Binary Heap**,
   - **(b) an Unsorted Array**, and
   - **(c) a Sorted Array** (kept sorted descending so min is at the back)?
   Explain in full!

---

## 2. How to Approach This Problem (Exam Mental Model)

### The "Aha!" Moment (Draining a Min-Heap Yields Sorted Order!)
Since you are **NOT allowed** to touch `h.items[]`, how can you detect duplicates using only `extractMin()`?
- Every call to `h.extractMin()` pulls out elements in **non-decreasing (sorted) order**!
- In sorted order, **all duplicates appear right next to each other!**
- So simply remember `lastInserted` (with a `bool hasLast` flag):
  1. Drain `h` into a temporary `MinHeap temp`: only call `temp.insert(val)` if `!hasLast || val != lastInserted`.
  2. Drain `temp` back into `h` so `h` holds the deduplicated elements!

---

## 3. Detailed Step-by-Step Trace

Input `h` contains `{5, 2, 5, 1, 2, 8}`:

| Step | `val = h.extractMin()` | `hasLast` & `lastInserted` | Keep (`val != last`)? | `temp` Contents |
| :---: | :---: | :--- | :---: | :--- |
| 1 | `1` | `false` | **Yes** -> `last = 1` | `{1}` |
| 2 | `2` | `true`, `last = 1` | **Yes** -> `last = 2` | `{1, 2}` |
| 3 | `2` | `true`, `last = 2` | **No (dup!)** | `{1, 2}` |
| 4 | `5` | `true`, `last = 2` | **Yes** -> `last = 5` | `{1, 2, 5}` |
| 5 | `5` | `true`, `last = 5` | **No (dup!)** | `{1, 2, 5}` |
| 6 | `8` | `true`, `last = 5` | **Yes** -> `last = 8` | `{1, 2, 5, 8}` |

Second loop drains `temp` back into `h` -> `h` now holds **`{1, 2, 5, 8}`**!

---

## 4. Full Exam-Style Complexity Comparison (How to Get Full Points!)

Our function runs:
- **Loop 1:** `n` calls to `h.extractMin()` + up to `n` calls to `temp.insert()`.
- **Loop 2:** up to `n` calls to `temp.extractMin()` + up to `n` calls to `h.insert()`.

Now plug in the cost of `insert` and `extractMin` for each underlying implementation:

| Underlying Priority Queue Implementation | `insert(x)` Cost | `extractMin()` Cost | Total Time of `removeDuplicates` | Why? |
| :--- | :---: | :---: | :---: | :--- |
| **(a) Binary Heap** | $O(\log n)$ | $O(\log n)$ | **$O(n \log n)$** | `n` extracts ($n \cdot O(\log n)$) + at most `n` inserts ($n \cdot O(\log n)$) in each loop -> $O(n \log n)$. |
| **(b) Unsorted Array** | $O(1)$ | $O(n)$ | **$O(n^2)$** | Appending at the back is $O(1)$, but every `extractMin()` must linearly scan all remaining elements to find the minimum -> $\sum_{i=1}^{n} i = O(n^2)$. |
| **(c) Sorted Array** *(descending, min at end)* | $O(n)$ | $O(1)$ | **$O(n^2)$** | Removing the min at the back is $O(1)$, but every `insert()` shifts elements to maintain sorted order -> $\sum_{i=1}^{n} i = O(n^2)$. |

**Takeaway:** A **Binary Heap** is the *only* one of the three that balances both `insert` and `extractMin` at $O(\log n)$, beating both unsorted and sorted arrays by a factor of $n / \log n$!

---

## 5. Implementation

- **Pure ADT C++:** [01-deduplicate-and-complexity.cpp](01-deduplicate-and-complexity.cpp)
