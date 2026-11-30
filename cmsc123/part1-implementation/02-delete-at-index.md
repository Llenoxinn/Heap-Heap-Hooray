# Part 1 — 02. `deleteAt(int index)` Without Calling `remove()` / `extractMin()`

- **Exam Part:** Part 1 — Implementation (Constrained Deletion)
- **Exam Parallel:** Direct Heap analogue of *Exam 1B (implement `~list()` directly without calling `pop_front`, $O(1)$ space)*
- **Constraints:** **$O(\log n)$ time**, **$O(1)$ auxiliary space**, **NOT allowed to call `remove()`, `extractMin()`, or `decreaseKey()`**

---

## 1. Problem Statement

Implement `bool MinHeap::deleteAt(int index)` that removes the element at an arbitrary 1-based position `index` (`1 <= index <= size`) in a `MinHeap` and restores the Min-Heap property directly inside `deleteAt` (without calling other heap operations). Return `false` if `index` is out of bounds.

---

## 2. How to Approach This Problem (Exam Mental Model)

### The #1 Exam Bug (Why Only `minHeapify` Downward FAILS!)
When deleting the **root (`index == 1`)**, replacing `items[1]` with `items[size]` only ever needs **percolate DOWN** (because the root has no parent).
- **TRAP:** When deleting an **arbitrary interior node `index > 1`**, `items[size]` comes from an unrelated subtree! It might be:
  1. **Smaller than its new parent** (`items[index] < items[index / 2]`) -> MUST **percolate UP**!
  2. **Larger than one of its new children** -> MUST **percolate DOWN**!

**Concrete Counterexample Where Percolate-Down-Only Fails:**
```text
Min-Heap:  items[1..7] = [1, 50, 2, 60, 70, 3, 4]
                 1
               /   \
             50     2
            /  \   / \
           60  70 3   4
```
Delete `index = 4` (`60`):
- Replace `items[4]` with last element `items[7] = 4` -> `items[4] = 4`, parent is `items[2] = 50`!
- `4 < 50` violates the Min-Heap property **UPWARD**! Percolating down does nothing (4 is a leaf), leaving `50` above `4` — **broken heap!**
- Percolating **UP** swaps `4` with `50` -> `1` above `4` above `50` -> **valid heap!**

### The Clean Rule
1. Validate `if (index < 1 || index > size) return false;`.
2. Replace `items[index] = items[size]; size--;`.
3. If `index > size` (we deleted the very last element), we're already done -> return `true`.
4. **Decide direction:**
   - If `index > 1 && items[index] < items[index / 2]`, **percolate UP** iteratively.
   - Else, **percolate DOWN** iteratively.

### Why Iterative (Not Recursive)?
An exam constraint saying **"constant space only ($O(1)$)"** penalizes recursive `minHeapify` because recursion uses $O(\log n)$ stack frames! Both `while` loops below use strict **$O(1)$ space**.

---

## 3. Detailed Step-by-Step Trace

Starting heap: `items[1..7] = [1, 50, 2, 60, 70, 3, 4]`

| Operation | Step 1: Swap in `items[size]` | Direction Check | Percolation | Resulting `items[1..size]` |
| :--- | :--- | :--- | :--- | :--- |
| `deleteAt(4)` (`60`) | `items[4] = 4`, `size = 6` | `4 < parent(50)` -> **UP** | `4` swaps with `50` (`curr: 4 -> 2`); `4 >= 1` stop | `[1, 4, 2, 50, 70, 3]` |
| `deleteAt(1)` (`1`) | `items[1] = 3`, `size = 5` | `index == 1` -> **DOWN** | `3 > minChild(2)` -> `2` moves up (`curr: 1 -> 3`) | `[2, 4, 3, 50, 70]` |
| `deleteAt(5)` (`70`) | `size = 4`, `index(5) > size(4)` | None (deleted last) | Done immediately | `[2, 4, 3, 50]` |

---

## 4. Time & Space Complexity (Exam Answer Format)

- **Time Complexity:** **$O(\log n)$** — only ONE direction (either percolate up to the root or percolate down to a leaf) executes, traversing at most the height $\lfloor \log_2 n \rfloor$ of the complete binary tree.
- **Space Complexity:** **$O(1)$ auxiliary space** — strictly iterative loops with scalar local variables.

---

## 5. Implementation

- **Pure Raw-Array C++:** [02-delete-at-index.cpp](02-delete-at-index.cpp)
