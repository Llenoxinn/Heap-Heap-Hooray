# Part 2 — 06. Running Median Using Two Heap ADTs + Structure Comparison

- **Exam Part:** Part 2 — Application (Combining Two Heap ADTs + Full Complexity Comparison)
- **Allowed Operations ONLY:** `insert(x)`, `getMin()`/`getMax()`, `extractMin()`/`extractMax()`, `getSize()`

---

## 1. Problem Statement

Design a `StreamMedian` class using **one `MaxHeap` and one `MinHeap`** (calling ONLY their public ADT methods) that supports:
- `addNumber(int x)` in **$O(\log n)$ time**
- `getMedian()` in **$O(1)$ time**

Then compare the time complexity of `addNumber` and `getMedian` if you implemented `StreamMedian` using:
1. **Two Binary Heaps (`MaxHeap` + `MinHeap`)**
2. **A Sorted Array**
3. **An Unsorted Linked List**

---

## 2. How to Approach This Problem (Exam Mental Model)

### Combining Two Black-Box ADTs
Keep the smaller half of all numbers in `MaxHeap lower` and the larger half in `MinHeap upper`:
- **3-Line `addNumber(x)` (Zero Edge-Case Bugs):**
  1. `lower.insert(x)`
  2. `upper.insert(lower.extractMax())` *(guarantees every item in `lower <=` every item in `upper`)*
  3. `if (upper.getSize() > lower.getSize()) lower.insert(upper.extractMin())` *(guarantees `lower` has equal size or 1 more element)*
- **`getMedian()`:**
  - If `lower.getSize() > upper.getSize()`, return `(double)lower.getMax()`.
  - Else return `(lower.getMax() + upper.getMin()) / 2.0`.

---

## 3. Detailed Step-by-Step Trace

Stream: `5, 15, 1, 3`

| Step | `addNumber(x)` | `lower` (Max-Heap) | `upper` (Min-Heap) | `getMedian()` |
| :---: | :---: | :--- | :--- | :---: |
| 1 | `5` | `[5]` (max `5`) | `[]` | **`5.0`** |
| 2 | `15` | `[5]` (max `5`) | `[15]` (min `15`) | **`10.0`** |
| 3 | `1` | `[5, 1]` (max `5`) | `[15]` (min `15`) | **`5.0`** |
| 4 | `3` | `[3, 1]` (max `3`) | `[5, 15]` (min `5`) | **`4.0`** |

---

## 4. Full Exam-Style Complexity Comparison (Exam 2C Format)

| Underlying Data Structure | `addNumber(x)` | `getMedian()` | Explanation |
| :--- | :---: | :---: | :--- |
| **Two Binary Heaps** (`MaxHeap` + `MinHeap`) | **$O(\log n)$** | **$O(1)$** | At most 2 `insert` + 2 `extract` calls ($O(\log n)$ each); `getMedian()` only peeks at `getMax()` and `getMin()` in $O(1)$. |
| **Sorted Array** | **$O(n)$** | **$O(1)$** | Binary search finds the position in $O(\log n)$, but shifting elements right to insert takes $O(n)$; reading `arr[n/2]` is $O(1)$. |
| **Unsorted Linked List** | **$O(1)$** | **$O(n \log n)$** *(or $O(n)$ via Quickselect)* | Prepending to `head` is $O(1)$, but finding the median requires scanning/sorting the entire list. |

---

## 5. Implementation

- **Pure ADT C++:** [06-running-median-adt.cpp](06-running-median-adt.cpp)
