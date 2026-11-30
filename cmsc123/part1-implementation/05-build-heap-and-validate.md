# Part 1 — 05. `buildHeap(int arr[], int n)` & `isValidMinHeap()` (Without Calling `insert()`)

- **Exam Part:** Part 1 — Implementation (Bottom-Up Floyd's Algorithm + Validation)
- **Constraints:** **$O(n)$ time**, **$O(1)$ extra space**, **NOT allowed to call `insert()`**

---

## 1. Problem Statement

1. Implement `void MinHeap::buildHeap(int arr[], int n)` that loads `arr[0..n-1]` into `items[1..n]` and turns it into a valid Min-Heap in **$O(n)$ time** without calling `insert()`.
2. Implement `bool MinHeap::isValidMinHeap()` that verifies whether `items[1..size]` satisfies the Min-Heap property in **$O(n)$ time** and **$O(1)$ space**.

---

## 2. How to Approach This Problem (Exam Mental Model)

### Why Calling `insert()` `n` Times Fails the Constraint
Calling `insert()` `n` times percolates elements **UP** from the bottom. Half of all nodes are **leaves** at depth $\log n$, so each of those $n/2$ leaves can travel all the way up $\log n$ levels -> **$O(n \log n)$**!

### The "Aha!" Moment (Floyd's Bottom-Up `buildHeap` = $O(n)$!)
Flip the direction: percolate **DOWN** starting from the **last internal (non-leaf) node `size / 2`** down to `1`!
- **Why start at `size / 2`?** Every index from `size / 2 + 1` to `size` is a **leaf** (it has no children, so it's ALREADY a valid 1-node Min-Heap!).
- **Why is this $O(n)$ instead of $O(n \log n)$?**
  - $n/2$ nodes (leaves) do **0** work!
  - $n/4$ nodes are at height 1 -> at most **1** swap each.
  - $n/8$ nodes are at height 2 -> at most **2** swaps each.
  - Only **1** node (the root) can travel height $\log n$.
  - Summing the series: $\sum_{h=0}^{\log n} \frac{n}{2^{h+1}} \cdot h \le n \sum_{h=0}^{\infty} \frac{h}{2^{h+1}} = n \cdot 1 = \mathbf{O(n)}$!

### Validating `isValidMinHeap()` in $O(n)$
Only internal nodes `i = 1 .. size / 2` have children (`left = 2 * i`, `right = 2 * i + 1`). Check:
- `if (left <= size && items[i] > items[left]) return false;`
- `if (right <= size && items[i] > items[right]) return false;`
- Remember to guard `right <= size` because when `size` is even, the last internal node `size / 2` has a left child (`size`) and **NO right child** (`size + 1`)!

---

## 3. Detailed Step-by-Step Trace

Input: `arr = [40, 20, 30, 10, 50, 5, 15]` (`n = 7`)

Copy into `items[1..7] = [40, 20, 30, 10, 50, 5, 15]`. Last internal node = `7 / 2 = 3`.

| Step (`i`) | `items[i]` | Children (`2*i`, `2*i+1`) | Action (`minHeapify(i)`) | `items[1..7]` After Step |
| :---: | :---: | :--- | :--- | :--- |
| `i = 3` | `30` | `5` (idx 6), `15` (idx 7) | Swap `30` with `5` | `[40, 20, 5, 10, 50, 30, 15]` |
| `i = 2` | `20` | `10` (idx 4), `50` (idx 5) | Swap `20` with `10` | `[40, 10, 5, 20, 50, 30, 15]` |
| `i = 1` | `40` | `10` (idx 2), `5` (idx 3) | `40` sinks -> idx 3 (`5` up) -> idx 7 (`15` up) | **`[5, 10, 15, 20, 50, 30, 40]`** |

`isValidMinHeap()` checks `i = 1, 2, 3`: `5 <= 10, 15`; `10 <= 20, 50`; `15 <= 30, 40` -> **`true`**!

---

## 4. Time & Space Complexity (Exam Answer Format)

- **`buildHeap` Time:** **$O(n)$** — copying `n` elements takes $O(n)$, and Floyd's bottom-up heapification does at most $2n$ comparisons in total.
- **`isValidMinHeap` Time:** **$O(n)$** — checks at most `size / 2` internal nodes in $O(1)$ each.
- **Space Complexity:** **$O(1)$ auxiliary space** — both methods are strictly iterative.

---

## 5. Implementation

- **Pure Raw-Array C++:** [05-build-heap-and-validate.cpp](05-build-heap-and-validate.cpp)
