# Heap ADT — Complete Lecture & Study Notes

Comprehensive study notes on the **Binary Heap (Priority Queue ADT)** covering priority-queue motivation, formal order & structural invariants, 1-indexed vs. 0-indexed array mapping, hole-shift insertion & removal traces, in-place Heap Sort, complexity proofs, and clean from-scratch C++ implementations.

---

## 1. Preliminaries: Why Do We Need a Heap (Priority Queue)?

- A standard **Queue** enforces strict **FIFO (First-In, First-Out)** order: whoever arrives first is served first.
- In real systems, **FIFO often needs priority exceptions** — for example, boarding/cab queues prioritizing senior citizens or pregnant passengers, ER hospital triage, OS CPU task scheduling, or Dijkstra's shortest path.
- A **Priority Queue** overrides arrival order with a **priority key**: the item with the **highest priority** is always served first, regardless of when it arrived.
- A **Heap** is an **organized pile** (implemented as a complete binary tree) where the element at the **top (root)** always holds the highest priority:
  - **Min-Heap:** smallest value = highest priority (minimum sits at the root).
  - **Max-Heap:** largest value = highest priority (maximum sits at the root).

### Why Binary Heap Beats Naive Priority Queue Implementations

| Underlying Structure | `insert(x)` | `getMin()` / `getMax()` | `extractMin()` / `extractMax()` | Bottleneck |
| :--- | :---: | :---: | :---: | :--- |
| **Unsorted Array / Linked List** | $O(1)$ | $O(n)$ | $O(n)$ | Must scan everything to find min/max |
| **Sorted Array / Linked List** | $O(n)$ | $O(1)$ | $O(1)$ | Must shift/traverse to keep sorted order |
| **Binary Heap (Array-Backed)** | **$O(\log n)$** | **$O(1)$** | **$O(\log n)$** | Balanced $O(\log n)$ updates + $O(1)$ peek! |

---

## 2. The Two Defining Heap Invariants

A valid Binary Heap **must** satisfy **BOTH** the **Heap-Order Property** and the **Complete Binary Tree Structural Property**. Breaking *either* one means the tree is **NOT** a heap.

### A. Heap-Order Property
- **Min-Heap:** For every node `n`, `val(n) <= val(leftChild)` and `val(n) <= val(rightChild)`.
- **Max-Heap:** For every node `n`, `val(n) >= val(leftChild)` and `val(n) >= val(rightChild)`.
- **Important:** There is **NO** left-vs-right ordering between siblings! (A Heap is **not** a Binary Search Tree — searching for an arbitrary value takes $O(n)$, not $O(\log n)$.)

```text
   Valid Min-Heap                     Valid Max-Heap
         15                                 59
       /    \                             /    \
     30      20                         17      50
    /  \    /  \                       /  \    /  \
   56  90  42  26                     12   7  15   30
```

### B. Structural Property (The 5 Rules of a Complete Binary Tree)

A heap is not just any binary tree — it is a **Complete Binary Tree** (filled level-by-level, strictly **left to right**). Equivalently, all 5 of these structural rules must hold:

| # | Structural Rule | Valid Example | Invalid Counterexample (Why It Fails) |
| :---: | :--- | :--- | :--- |
| **1** | **Filled left to right** (no gaps before the last node) | `15 -> (30 -> 56, 90), (20 -> 42)` | `15 -> (30 -> 56, _), (20 -> 42, 26)` — gap at `30`'s right child! |
| **2** | **All leaves are at depth `d` or `d - 1` only** | Leaves at depth `2` and `3` | Root `59` has leaf `50` at depth `1` while `6, 2` are at depth `3` (gap of 2 levels!) |
| **3** | **All leaves at depth `d - 1` sit to the RIGHT of all leaves at depth `d`** | Depth `3` leaves on far left; depth `2` leaves to their right | `59 -> (17 [leaf, depth 1]), (50 -> 6, 2 [depth 2])` — shallow leaf is on the *left*! |
| **4** | **At most ONE node has only 1 child, and that child MUST be a LEFT child** | `56 -> left(60)` only | Two 1-child nodes (`17 -> 12` and `50 -> 6`), OR a single RIGHT child (`17 -> right(10)`) |
| **5** | **If a 1-child node exists, its child MUST be the rightmost leaf at depth `d`** | `20 -> left(42)` is the last leaf | `17 -> left(10)` has 1 child while `50 -> (6, 2)` sits to its right at depth `d`! |

> **Height Guarantee:** Because every level $0, 1, \dots, d-1$ is completely full, a heap of $n$ nodes has height $h = \lfloor \log_2 n \rfloor$. That tight height bound is **why** both `insert` and `remove` are guaranteed $O(\log n)$ worst-case (unlike an unbalanced BST, which can degrade to $O(n)$!).

---

## 3. Array Representation (Level-Order Mapping)

Because a Complete Binary Tree has **zero gaps**, we never need `Node* left` / `Node* right` pointers! Storing nodes in **level-order** inside a flat array eliminates pointer overhead and maximizes CPU cache locality.

### 1-Indexed Array (Index `0` Unused — Used in CMSC 123)
```text
Index:   0    1    2    3    4    5    6    7    8    9
Value:  [X] [ 1] [ 2] [10] [ 4] [ 5] [20] [15] [33] [30]
             ^
            root
```
- **Root:** `items[1]`
- **Parent of `i`:** `items[i / 2]` (exists iff `i / 2 > 0`, i.e., `i > 1`)
- **Left child of `i`:** `items[2 * i]` (exists iff `2 * i <= size`)
- **Right child of `i`:** `items[2 * i + 1]` (exists iff `2 * i + 1 <= size`)
- **Last internal (non-leaf) node:** `size / 2`
- **Leaves:** indices `size / 2 + 1` through `size`

### 0-Indexed Array (Used in `heapSort.cpp` & Standard C++ Arrays)
- **Root:** `arr[0]`
- **Parent of `i`:** `arr[(i - 1) / 2]` (exists iff `i > 0`)
- **Left child of `i`:** `arr[2 * i + 1]` (exists iff `2 * i + 1 < n`)
- **Right child of `i`:** `arr[2 * i + 2]` (exists iff `2 * i + 2 < n`)
- **Last internal (non-leaf) node:** `n / 2 - 1`

---

## 4. Operation 1: `insert(x)` — Fill Left-to-Right + Hole-Shift Percolate Up

### How It Works
1. Place the new element `x` at the **next open leaf slot** (`items[++size]`) — this immediately preserves the Complete Binary Tree shape!
2. **Percolate Up (Hole-Shift Optimization):**
   - Instead of doing a 3-assignment `swap` at every level, save `x` in a temporary variable and **shift parents DOWN** (`items[curr] = items[curr / 2]`) while `curr / 2 > 0 && x < items[curr / 2]`.
   - When `x >= parent` or `curr == 1`, drop `x` into its final slot **once**: `items[curr] = x`!
   - This cuts memory writes by ~3x compared to repeated swaps!

### Complete Side-by-Side Trace: Inserting `15, 30, 5, 2, 4, 20, 10, 33, 1`

| Step | Insert `x` | Placed at Index | Comparisons & Hole Shifts (Parent Moves Down) | Final `items[1..size]` |
| :---: | :---: | :---: | :--- | :--- |
| 1 | `15` | `1` | Root (`curr/2 == 0`), done | `[15]` |
| 2 | `30` | `2` | Compare `30` vs parent `items[1]=15`: `30 >= 15` -> stop | `[15, 30]` |
| 3 | `5` | `3` | `5 < items[1]=15` -> shift `15` to idx `3`, drop `5` at idx `1` | `[5, 30, 15]` |
| 4 | `2` | `4` | `2 < 30` (shift `30`->`4`); `2 < 5` (shift `5`->`2`); drop `2` at `1` | `[2, 5, 15, 30]` |
| 5 | `4` | `5` | `4 < items[2]=5` (shift `5`->`5`); `4 >= items[1]=2` -> drop `4` at `2` | `[2, 4, 15, 30, 5]` |
| 6 | `20` | `6` | `20 >= items[3]=15` -> stop | `[2, 4, 15, 30, 5, 20]` |
| 7 | `10` | `7` | `10 < items[3]=15` (shift `15`->`7`); `10 >= items[1]=2` -> drop `10` at `3` | `[2, 4, 10, 30, 5, 20, 15]` |
| 8 | `33` | `8` | `33 >= items[4]=30` -> stop | `[2, 4, 10, 30, 5, 20, 15, 33]` |
| 9 | `1` | `9` | `1 < 30` (`30`->`9`), `1 < 4` (`4`->`4`), `1 < 2` (`2`->`2`), drop `1` at `1` | **`[1, 2, 10, 4, 5, 20, 15, 33, 30]`** |

### Visual Tree After Step 9 (`insert(1)` Completes)

```mermaid
graph TD
    N1["1 (idx 1)"] --> N2["2 (idx 2)"]
    N1 --> N3["10 (idx 3)"]
    N2 --> N4["4 (idx 4)"]
    N2 --> N5["5 (idx 5)"]
    N3 --> N6["20 (idx 6)"]
    N3 --> N7["15 (idx 7)"]
    N4 --> N8["33 (idx 8)"]
    N4 --> N9["30 (idx 9)"]
```

---

## 5. Operation 2: `remove()` / `extractMin()` — Replace Root + Percolate Down

### How It Works
1. Save the minimum `minVal = items[1]` (the root).
2. Move the **rightmost leaf at depth `d`** (`items[size]`) into the root hole, and decrement `size--` (this preserves the Complete Binary Tree shape!).
3. **Percolate Down (`minHeapify(1)` with Hole-Shift):**
   - Save `x = items[1]`.
   - While `curr * 2 <= size` (node has at least a left child):
     - Pick the **smaller** of the left child (`2 * curr`) and right child (`2 * curr + 1`, if it exists).
     - If `items[smallerChild] < x`, shift `items[smallerChild]` **UP** into `items[curr]` and move `curr = smallerChild`.
     - Otherwise `x <= both children` -> `break`!
   - Drop `x` into its final hole: `items[curr] = x`.

### Step-by-Step Removal Trace (Starting from `[1, 2, 10, 4, 5, 20, 15, 33, 30]`)

| Removal # | Extracted Min | Replacement `x` (`items[size]`) | Children Compared -> Smaller Picked | Active Heap `items[1..size]` | Freed Tail (if Swapped for Heap Sort!) |
| :---: | :---: | :---: | :--- | :--- | :--- |
| 1 | **`1`** | `30` (idx 9) | `(2, 10)->2`; `(4, 5)->4`; `(33)->30<=33` stop -> drop `30` at idx `4` | `[2, 4, 10, 30, 5, 20, 15, 33]` | `[1]` |
| 2 | **`2`** | `33` (idx 8) | `(4, 10)->4`; `(30, 5)->5`; leaf -> drop `33` at idx `5` | `[4, 5, 10, 30, 33, 20, 15]` | `[2, 1]` |
| 3 | **`4`** | `15` (idx 7) | `(5, 10)->5`; `(30, 33)->15<=30` stop -> drop `15` at idx `2` | `[5, 15, 10, 30, 33, 20]` | `[4, 2, 1]` |
| 4 | **`5`** | `20` (idx 6) | `(15, 10)->10`; leaf (`size=5`, idx 3 has no children) -> drop `20` at idx `3` | `[10, 15, 20, 30, 33]` | `[5, 4, 2, 1]` |

### The In-Place Heap Sort Insight!
Look at the **Freed Tail** column above!
- Every time you remove the root from a **Min-Heap** and **swap** it into the vacated `items[size]` slot before decrementing `size--`, the removed minimums pile up from right to left as `[..., 5, 4, 2, 1]` -> **Descending In-Place Heap Sort** in $O(n \log n)$ time and $O(1)$ extra space!
- Do the exact same thing with a **Max-Heap**, and the removed maximums pile up at the back as `[..., 20, 30, 33]` -> **Ascending In-Place Heap Sort**!

---

## 6. Bottom-Up `buildHeap` ($O(n)$) & Extended Operations

### Why Floyd's `buildHeap` Is $O(n)$ (Not $O(n \log n)$!)
If you start with an arbitrary unsorted array of `n` elements:
- Calling `insert()` `n` times percolates leaves **UP** -> $O(n \log n)$.
- Calling `minHeapify(i)` from `i = size / 2` down to `1` percolates internal nodes **DOWN**:
  - $n/2$ leaves do **0** work.
  - $n/4$ nodes at height 1 do at most **1** step.
  - $n/8$ nodes at height 2 do at most **2** steps.
  - Total work $\le n \sum_{h=0}^{\infty} \frac{h}{2^{h+1}} = \mathbf{O(n)}$!

### Complete Operations Complexity Reference

| Operation | Time Complexity | Auxiliary Space | Notes |
| :--- | :---: | :---: | :--- |
| `getMin()` / `getMax()` | **$O(1)$** | $O(1)$ | Direct read of `items[1]` |
| `insert(x)` | **$O(\log n)$** | $O(1)$ | Append at `items[++size]` + iterative `heapifyUp` |
| `remove()` / `extractMin()` | **$O(\log n)$** | $O(1)$ | Replace root with `items[size--]` + iterative `minHeapify(1)` |
| `decreaseKey(i, newVal)` *(Min-Heap)* | **$O(\log n)$** | $O(1)$ | Lower `items[i]` + `heapifyUp(i)` |
| `increaseKey(i, newVal)` *(Min-Heap)* | **$O(\log n)$** | $O(1)$ | Raise `items[i]` + `minHeapify(i)` |
| `deleteAt(i)` *(arbitrary index)* | **$O(\log n)$** | $O(1)$ | Replace `items[i]` with `items[size--]`, then percolate **UP or DOWN**! |
| `buildHeap(arr, n)` *(Floyd's)* | **$O(n)$** | $O(1)$ | Bottom-up `minHeapify` from `n / 2` down to `1` |
| `heapSort(arr, n)` | **$O(n \log n)$** | $O(1)$ | $O(n)$ build + $n - 1$ extractions of $O(\log n)$ |
| `search(x)` / `findMax()` *(in Min-Heap)* | **$O(n)$** | $O(1)$ | No BST ordering; max in Min-Heap lives in leaves `n/2 + 1 .. n` |

---

## 7. Complete From-Scratch C++ Implementation (1-Indexed Min-Heap)

Iterative, zero STL containers, no globals/`const`/`static` — matching `Heap-Implementation-OPTIMIZED.cpp` with all bugs fixed:

```cpp
#include <iostream>
#define MAX 100
using namespace std;

class MinHeap {
private:
    int items[MAX];
    int size;

    // Hole-shift percolate up: O(log n) time, O(1) space
    void heapifyUp(int curr) {
        int x = items[curr];
        while (curr / 2 > 0 && x < items[curr / 2]) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    // Hole-shift percolate down: O(log n) time, O(1) space
    void minHeapify(int curr) {
        int x = items[curr];
        while (curr * 2 <= size) {
            int s = curr * 2;
            if (s + 1 <= size && items[s + 1] < items[s]) {
                s++;
            }
            if (items[s] < x) {
                items[curr] = items[s];
                curr = s;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MinHeap() { size = 0; }

    bool insert(int x) {
        if (size >= MAX - 1) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    int getMin() {
        if (size == 0) return -1;
        return items[1];
    }

    int extractMin() {
        if (size == 0) return -1;
        int minVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return minVal;
    }

    bool decreaseKey(int i, int newVal) {
        if (i < 1 || i > size || newVal > items[i]) return false;
        items[i] = newVal;
        heapifyUp(i);
        return true;
    }

    // O(n) Floyd's bottom-up construction
    void buildHeap(int arr[], int n) {
        if (n > MAX - 1) n = MAX - 1;
        size = n;
        for (int i = 0; i < n; i++) items[i + 1] = arr[i];
        for (int i = size / 2; i >= 1; i--) minHeapify(i);
    }

    bool isEmpty() { return size == 0; }
    int getSize() { return size; }
};
```

*(To turn this into a **Max-Heap**, simply flip `<` to `>` in `heapifyUp` and `minHeapify`!)*

---

## 8. Quick Exam Traps Checklist

1. **Forgetting to check `s + 1 <= size`** before reading the right child `items[s + 1]` (causes out-of-bounds read when a node has only a left child!).
2. **Writing `items[++size] == x` instead of `=`** (assignment vs. comparison bug — always compile with `-Wall -Wextra`!).
3. **Only percolating DOWN in `deleteAt(index)`:** If `index > 1`, the replacement `items[size]` might be *smaller* than `items[index / 2]` and need to percolate **UP**!
4. **Assuming Heap is sorted or searchable in $O(\log n)$:** Only the root is guaranteed to be the global min/max; the 2nd smallest is one of the root's two children (`items[2]` or `items[3]`), and the maximum in a Min-Heap can be *any* leaf (`size/2 + 1 .. size`).
5. **Recursion under "$O(1)$ space" constraint:** Always write `heapifyUp` and `minHeapify` with `while` loops so space is strictly $O(1)$.
