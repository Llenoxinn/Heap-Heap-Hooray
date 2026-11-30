# Part 1 — 03. `DualHeap` — Two Heaps Inside One Single Array

- **Exam Part:** Part 1 — Implementation (Multi-Structure Packing + Complete Class Declaration)
- **Exam Parallel:** Direct Heap analogue of *Exam 1C (2 queues kept in a single doubly-linked list, `queueIndex = 1` or `2`)*
- **Constraints:** Complete `private:` data members; `insert(int heapIndex, int data)` and `extract(int heapIndex)` in **$O(\log n)$ time** and **$O(1)$ space**

---

## 1. Problem Statement

Store **two independent heaps inside ONE fixed-size array `items[MAX]`**:
- `heapIndex == 1`: a **Min-Heap** growing rightward from the **left** end of `items[]`.
- `heapIndex == 2`: a **Max-Heap** growing leftward from the **right** end of `items[]`.

Both heaps share the same capacity dynamically — the structure is full ONLY when `size1 + size2 == MAX` (their two ends meet!).

---

## 2. How to Approach This Problem (Exam Mental Model)

### Why Not Just Split the Array 50/50?
If you hard-split `items[0..MAX/2-1]` and `items[MAX/2..MAX-1]`, Heap 1 overflows at `MAX/2` even when Heap 2 is completely empty!
- **Optimal Packing (Two-Ends Growth):**
  - **Heap 1 (Min-Heap, logical 1-based index `i` in `1..size1`):** maps to physical index **`i - 1`** (`0, 1, 2, ...` growing right).
  - **Heap 2 (Max-Heap, logical 1-based index `i` in `1..size2`):** maps to physical index **`MAX - i`** (`MAX-1, MAX-2, MAX-3, ...` growing left).

```text
Physical Array items[0 .. MAX-1]:
[ H1[1], H1[2], H1[3],  ... free space ... , H2[3], H2[2], H2[1] ]
  ^ idx 0   ---> grows right       grows left <---   idx MAX-1 ^
```

### The Genius of Logical-to-Physical Mapping Helpers
Writing `pos1(int logical)` = `logical - 1` and `pos2(int logical)` = `MAX - logical` lets you use the **EXACT same 1-indexed binary heap formulas** (`parent = curr / 2`, `left = curr * 2`, `right = curr * 2 + 1`) for **BOTH** heaps! Zero messy mirrored-index bugs!

### Complete `private:` Declaration (Exam 5 pts)
```cpp
private:
    int items[MAX];
    int size1; // Min-Heap count (grows from index 0 rightward)
    int size2; // Max-Heap count (grows from index MAX - 1 leftward)
```

### Key Invariants & Edge Cases
- **Full condition:** `size1 + size2 >= MAX` — both heaps share 100% of the array with zero wasted space!
- **Invalid `heapIndex`:** If `heapIndex != 1 && heapIndex != 2`, return `false` / `-1`.
- **Empty extract:** If `size1 == 0` (for Heap 1) or `size2 == 0` (for Heap 2), return `-1`.

---

## 3. Detailed Step-by-Step Trace (`MAX = 8`)

| Operation | `size1` | `size2` | Physical Array `items[0..7]` (`_` = free) |
| :--- | :---: | :---: | :--- |
| `insert(1, 30)` | 1 | 0 | `[30, _, _, _, _, _, _, _]` |
| `insert(1, 10)` | 2 | 0 | `[10, 30, _, _, _, _, _, _]` |
| `insert(2, 5)` | 2 | 1 | `[10, 30, _, _, _, _, _, 5]` |
| `insert(2, 99)` | 2 | 2 | `[10, 30, _, _, _, _, 5, 99]` |
| `insert(2, 40)` | 2 | 3 | `[10, 30, _, _, _, 40, 5, 99]` |
| `extract(1)` -> **`10`** | 1 | 3 | `[30, _, _, _, _, 40, 5, 99]` |
| `extract(2)` -> **`99`** | 1 | 2 | `[30, _, _, _, _, _, 5, 40]` |

---

## 4. Time & Space Complexity (Exam Answer Format)

- **`insert(heapIndex, data)`:** **$O(\log n)$** where $n$ is `size1` or `size2` (iterative percolate up).
- **`extract(heapIndex)`:** **$O(\log n)$** (iterative percolate down).
- **Space Complexity:** **$O(1)$ auxiliary space**; total array space is fixed `MAX`, shared dynamically between both heaps.

---

## 5. Implementation

- **Pure Raw-Array C++:** [03-dual-heap-single-array.cpp](03-dual-heap-single-array.cpp)
