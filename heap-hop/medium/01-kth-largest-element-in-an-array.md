# 01. Kth Largest Element in an Array (LeetCode #215)

- **Difficulty:** Medium
- **Pattern:** Opposite-Heap Top-K Selection (Min-Heap of Size $k$)
- **Reference:** [LeetCode 215 — Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/)

---

## 1. Problem Statement

Given an unsorted integer array `nums` and an integer `k`, return the **`k`-th largest** element in the array. Note that it is the `k`-th largest in sorted order, not the `k`-th distinct element.

**Example:**
- `nums = [3, 2, 1, 5, 6, 4]`, `k = 2` -> sorted descending is `[6, 5, 4, 3, 2, 1]` -> 2nd largest is **`5`**.
- `nums = [3, 2, 3, 1, 2, 4, 5, 5, 6]`, `k = 4` -> sorted descending is `[6, 5, 5, 4, 3, 3, 2, 2, 1]` -> 4th largest is **`4`**.

---

## 2. How to Approach This Problem (Mental Model)

### Brute Force First (Why We Can Beat It)
Sorting the whole array takes $O(n \log n)$ and computes the exact rank of *every* element — even the $n - k$ tiny elements we don't care about at all!

### The "Aha!" Moment (Why Heap?)
Imagine you are hiring the **top `k` candidates** out of `n` applicants, and you only have `k` chairs in the waiting room:
- Every time a new applicant walks in, let them sit down.
- If there are now `k + 1` people in the room, ask the **weakest person in the room** to leave!
- When all `n` applicants have been interviewed, the `k` people left in the room are the **top `k`**, and the **weakest person still sitting in the room** is the exact `k`-th best!

### Min-Heap vs. Max-Heap Decision Rule
- **Want `k`-th LARGEST -> Use a MIN-Heap of size `k`.**
- Why? Because `extractMin()` removes the *smallest* element in the room in $O(\log k)$, leaving only the `k` largest elements. At the end, `getMin()` is the exact `k`-th largest.
- *(Alternative: building a Max-Heap of all `n` elements and popping `k` times works in $O(n + k \log n)$ and uses $O(n)$ space, whereas the size-`k` Min-Heap uses only **$O(k)$ space** and works even on an infinite stream!)*

### Step-by-Step Algorithm (Plain English)
1. Create an empty `MinHeap`.
2. For each number `num` in `nums`:
   - `heap.insert(num)`
   - If `heap.getSize() > k`, call `heap.extractMin()`.
3. Return `heap.getMin()`.

### Key Invariants & Edge Cases
- **Invariant:** After processing `i` elements (`i >= k`), the heap holds the exact `k` largest elements of `nums[0 .. i-1]`.
- **Duplicates:** Duplicates are allowed and preserved normally; if two `5`s are in the top `k`, both stay in the heap.
- **Negative numbers:** Works identically since `<` handles negatives naturally.
- **`k = 1`:** Heap stays size `1` and simply tracks the running maximum.

---

## 3. Detailed Step-by-Step Trace

Input: `nums = [3, 2, 1, 5, 6, 4]`, `k = 2`

| Step | Incoming `num` | Action | Evicted? | Min-Heap (sorted view) | Current Root (`getMin`) |
| :---: | :---: | :--- | :---: | :--- | :---: |
| 1 | `3` | Insert `3` (size 1 <= 2) | — | `[3]` | `3` |
| 2 | `2` | Insert `2` (size 2 <= 2) | — | `[2, 3]` | `2` |
| 3 | `1` | Insert `1` (size 3 > 2) | Pop `1` | `[2, 3]` | `2` |
| 4 | `5` | Insert `5` (size 3 > 2) | Pop `2` | `[3, 5]` | `3` |
| 5 | `6` | Insert `6` (size 3 > 2) | Pop `3` | `[5, 6]` | `5` |
| 6 | `4` | Insert `4` (size 3 > 2) | Pop `4` | `[5, 6]` | **`5`** |

Final Answer: `heap.getMin() =` **`5`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(n \log k)$ — each of the `n` numbers performs one insert and at most one extract on a heap whose size never exceeds `k + 1`. When $k \ll n$, this is significantly faster than $O(n \log n)$ sorting.
- **Space Complexity:** $O(k)$ — only `k + 1` elements ever sit in the heap.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #703 — Kth Largest Element in a Stream** (same size-`k` Min-Heap, wrapped in a class with `add()`)
- **LC #347 — Top K Frequent Elements** (same size-`k` Min-Heap, comparing `(val, freq)` by `freq`)
- **LC #973 — K Closest Points to Origin** (mirror image: Max-Heap of size `k` for the `k` *smallest* distances)

---

## 6. Implementations

- **Standard C++:** [01-kth-largest-element-in-an-array.cpp](01-kth-largest-element-in-an-array.cpp) — custom 1-indexed `MinHeap` backed by `std::vector`.
- **Pure Raw-Array C++:** [01-kth-largest-element-in-an-array-array.cpp](01-kth-largest-element-in-an-array-array.cpp) — zero STL containers; uses `int items[MAX]` and raw `int nums[], int n`.
