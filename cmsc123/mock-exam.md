# CMSC 123 — Mock Long Exam (Heaps & Priority Queues)

- **Total Points:** 100 points (Part 1: 50 pts · Part 2: 50 pts)
- **Suggested Time:** 90 minutes (write on paper first, then compare with the guides!)
- **Rules:** No STL containers (`vector`, `priority_queue`, `algorithm`, etc.). Assume 1-indexed array-based Binary Heap (`items[1..size]`, capacity `MAX`).

---

## 1. (50 points) Implementation

### A. `bool MinHeap::insertNoDuplicates(int x)` *(10 points)*
Implement `insertNoDuplicates(int x)` for a 1-indexed array-based `MinHeap` (`items[MAX]`, `size`). This insertion must maintain the Min-Heap property **and duplicates are not inserted** (return `false` if `x` is already in the heap or if the heap is full; return `true` if inserted).
- Solution must run in **$O(n)$ worst-case time** and consume **$O(1)$ auxiliary space** only.
- [Guide & Solution](part1-implementation/01-insert-no-duplicates.md)

### B. `bool MinHeap::deleteAt(int index)` *(10 points)*
Implement deletion of the element at an arbitrary 1-based `index` (`1 <= index <= size`) in a `MinHeap`.
- Must run in **$O(\log n)$ time** and **$O(1)$ auxiliary space** (iterative only).
- **Not allowed to call `remove()`, `extractMin()`, or `decreaseKey()`.**
- Hint: When `items[size]` replaces `items[index]`, it could be *smaller* than its new parent OR *larger* than its new children!
- [Guide & Solution](part1-implementation/02-delete-at-index.md)

### C. Two Heaps in a Single Array (`DualHeap`) *(15 points)*
Implement a `DualHeap` variant in which **2 heaps are kept in a single fixed-size array `items[MAX]`**:
- `heapIndex = 1`: **Min-Heap** growing from the **left** side of `items[]`.
- `heapIndex = 2`: **Max-Heap** growing from the **right** side of `items[]`.

Complete the `private:` data members below *(5 points)*, implement `bool insert(int heapIndex, int data)` *(5 points)*, and `int extract(int heapIndex)` *(5 points)*.
```cpp
class DualHeap {
private:
    // add necessary data members to solve the problem
public:
    DualHeap();
    bool insert(int heapIndex, int data); // 5 points
    int extract(int heapIndex);           // 5 points
};
```
- Both `insert` and `extract` must run in **$O(\log n)$ time** and **$O(1)$ space**.
- [Guide & Solution](part1-implementation/03-dual-heap-single-array.md)

### D. `void MinHeap::buildHeap(int arr[], int n)` & `bool MinHeap::isValidMinHeap()` *(15 points)*
1. Implement `buildHeap(int arr[], int n)` that copies `arr[0..n-1]` into `items[1..n]` and converts it into a valid Min-Heap in **$O(n)$ time** and **$O(1)$ extra space**. **Not allowed to call `insert()`.** *(10 points)*
2. Implement `isValidMinHeap()` in **$O(n)$ time** and **$O(1)$ space**. *(5 points)*
- [Guide & Solution](part1-implementation/05-build-heap-and-validate.md)

---

## 2. (50 points) Application

Given the following public ADT operations available for `MinHeap` and `MaxHeap`, implement the functions below. You may use one or more `MinHeap` / `MaxHeap` instances. **You may NOT access `private` data members (`items[]`, `size`) directly.**

| `MinHeap` | `MaxHeap` |
| :--- | :--- |
| `insert(int x)` | `insert(int x)` |
| `getMin()` | `getMax()` |
| `extractMin()` | `extractMax()` |
| `isEmpty()` | `isEmpty()` |
| `getSize()` | `getSize()` |

### A. `void removeDuplicates(MinHeap& h)` + Complexity Analysis *(15 points)*
1. Write a function that removes all duplicate values from `MinHeap h` using **only** Heap ADT operations, leaving `h` as a valid `MinHeap` of unique elements. *(10 points)*
2. What is the time complexity of your solution if the Priority Queue ADT were implemented using: **(i) a Binary Heap**, **(ii) an Unsorted Array**, and **(iii) a Sorted Array**? Explain in full. *(5 points)*
- [Guide & Solution](part2-application/01-deduplicate-and-complexity.md)

### B. `int kthSmallestPreserve(MinHeap& h, int k)` *(10 points)*
Return the `k`-th smallest element in `MinHeap h` (`1 <= k <= h.getSize()`) **without permanently modifying `h`** (when the function returns, `h` must contain the exact same elements it had before). Use only Heap ADT operations.
- [Guide & Solution](part2-application/02-kth-smallest-non-destructive.md)

### C. Minimum Cost to Connect Ropes *(10 points)*
A builder has `n` ropes of lengths `ropes[0..n-1]`. Connecting two ropes of lengths `a` and `b` costs `a + b` and produces one new rope of length `a + b`. Using only `MinHeap` ADT operations, return the **minimum total cost** to connect all `n` ropes into one single rope. Solution must run in **$O(n \log n)$** time.
- [Guide & Solution](part2-application/03-connect-ropes-adt.md)

### D. Running Median Stream *(15 points)*
Design a `StreamMedian` class using **one `MaxHeap` and one `MinHeap`** (ADT operations only) supporting:
- `addNumber(int x)` in **$O(\log n)$ time**
- `getMedian()` in **$O(1)$ time**

Explain what happens to the time complexity of `addNumber` and `getMedian` if you used a plain sorted array or an unsorted linked list instead.
- [Guide & Solution](part2-application/06-running-median-adt.md)
