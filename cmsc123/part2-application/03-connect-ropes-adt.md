# Part 2 — 03. Minimum Cost to Connect N Ropes (Greedy Story Problem — Pure ADT)

- **Exam Part:** Part 2 — Application (Story-Based Greedy ADT Problem)
- **Exam Parallel:** Direct Heap analogue of *Exam 2D (Hunger Games / Josephus story problem solved using ONLY Queue ADT operations)*
- **Allowed Operations ONLY:** `insert(x)`, `extractMin()`, `getSize()`, `isEmpty()`

---

## 1. Problem Statement

You are given `n` ropes with lengths `ropes[0..n-1]`. Connecting two ropes of lengths `a` and `b` costs **`a + b`** and produces a single merged rope of length `a + b`. Return the **minimum total cost** to connect all `n` ropes into one rope. *(If `n <= 1`, cost is `0`.)*

---

## 2. How to Approach This Problem (Exam Mental Model)

### Why Greedy "Two Smallest First" Is Optimal
Every time you merge two ropes, their lengths get added to the cost **now** AND will be added **again** in every future merge that involves the combined rope!
- Therefore, **long ropes should be merged as LATE as possible** (counted fewer times), while **short ropes should be merged FIRST** (same idea as Huffman Coding!).
- On every step, we need the **two shortest current ropes**, combine them, and put the new rope back into the pool -> **Min-Heap ADT**!

### Step-by-Step ADT Algorithm
1. Insert all `n` rope lengths into a `MinHeap h`.
2. `totalCost = 0`.
3. While `h.getSize() > 1`:
   - `first = h.extractMin()`
   - `second = h.extractMin()`
   - `cost = first + second`
   - `totalCost += cost`
   - `h.insert(cost)`
4. Return `totalCost`.

---

## 3. Detailed Step-by-Step Trace

Input: `ropes = [4, 3, 2, 6]`

| Merge # | `first = extractMin()` | `second = extractMin()` | Merge Cost | `totalCost` | Heap After `insert(cost)` |
| :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | `2` | `3` | `5` | `5` | `{4, 5, 6}` |
| 2 | `4` | `5` | `9` | `14` | `{6, 9}` |
| 3 | `6` | `9` | `15` | **`29`** | `{15}` |

`h.getSize() == 1` -> stop and return **`29`**!
*(Compare with naive left-to-right merging: `(4+3)=7`, `(7+2)=9`, `(9+6)=15` -> `7 + 9 + 15 = 31 > 29`!)*

---

## 4. Time & Space Complexity (Exam Answer Format)

- **Time Complexity:** **$O(n \log n)$**
  - `n` initial `insert()` calls: $O(n \log n)$.
  - Exactly `n - 1` merge iterations (each reduces `size` by 1), each performing 2 `extractMin()` + 1 `insert()` = $O(\log n)$ -> $O(n \log n)$ total.
- **Space Complexity:** **$O(n)$** for the `MinHeap`.

---

## 5. Implementation

- **Pure ADT C++:** [03-connect-ropes-adt.cpp](03-connect-ropes-adt.cpp)
