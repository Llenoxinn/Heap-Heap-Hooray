# Part 2 — 05. Sort a `k`-Sorted (Nearly Sorted) Array Using Only Heap ADT

- **Exam Part:** Part 2 — Application (Sliding-Window Min-Heap ADT)
- **Allowed Operations ONLY:** `insert(x)`, `extractMin()`, `isEmpty()`, `getSize()`
- **Constraint:** Must beat $O(n \log n)$ and run in **$O(n \log k)$** time!

---

## 1. Problem Statement

Given an integer array `arr[0..n-1]` where every element is at most **`k` positions away** from its final sorted position, sort `arr` in ascending order using ONLY `MinHeap` ADT operations in **$O(n \log k)$** time.

---

## 2. How to Approach This Problem (Exam Mental Model)

### Why Inserting All `n` Elements First Fails the $O(n \log k)$ Requirement
If you insert all `n` elements into a `MinHeap` and extract all `n` (standard Heap Sort), the heap grows to size `n`, costing $O(n \log n)$ — **not** $O(n \log k)$!

### The "Aha!" Moment (Where Can `sorted[0]` Possibly Be Hiding?)
Since every element is at most `k` slots away from its true sorted index:
- The true minimum (`sorted[0]`) MUST live somewhere inside `arr[0 .. k]` (the first **`k + 1`** elements)!
- Once you extract `sorted[0]` and insert `arr[k + 1]`, the true `sorted[1]` MUST live inside the heap of size `k + 1`!
- Keep the `MinHeap` capped at size **`k + 1`**:
  1. Insert the first `min(n, k + 1)` elements into `h`.
  2. For each remaining index `i` from `k + 1` to `n - 1`:
     - Write `arr[out++] = h.extractMin()`.
     - Call `h.insert(arr[i])`.
  3. Drain the remaining elements from `h` into `arr[out++]`.

Because `h.getSize()` NEVER exceeds `k + 1`, every `insert` and `extractMin` costs only **$O(\log k)$**!

---

## 3. Detailed Step-by-Step Trace

Input: `arr = [6, 5, 3, 2, 8, 10, 9]`, `k = 3` (window size `k + 1 = 4`)

1. Seed first `4` elements `{6, 5, 3, 2}` into `MinHeap`.

| Step | `extractMin()` -> `arr[out]` | Next `insert(arr[i])` | Heap After Step |
| :---: | :---: | :---: | :--- |
| `i = 4` (`8`) | `2` -> `arr[0]` | Insert `8` | `{3, 5, 6, 8}` |
| `i = 5` (`10`) | `3` -> `arr[1]` | Insert `10` | `{5, 6, 8, 10}` |
| `i = 6` (`9`) | `5` -> `arr[2]` | Insert `9` | `{6, 8, 9, 10}` |
| Drain | `6, 8, 9, 10` -> `arr[3..6]` | — | `{}` |

Final sorted array: **`[2, 3, 5, 6, 8, 9, 10]`**.

---

## 4. Time & Space Complexity (Exam Answer Format)

- **Time Complexity:** **$O(n \log k)$** — `n` total `insert` calls and `n` total `extractMin` calls, and the heap size never exceeds `k + 1`, so each operation takes $O(\log(k + 1)) = O(\log k)$.
- **Space Complexity:** **$O(k)$** for the `MinHeap` of size `k + 1`.

---

## 5. Implementation

- **Pure ADT C++:** [05-nearly-sorted-adt.cpp](05-nearly-sorted-adt.cpp)
