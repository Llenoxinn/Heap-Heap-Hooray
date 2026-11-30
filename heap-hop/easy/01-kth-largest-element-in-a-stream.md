# 01. Kth Largest Element in a Stream (LeetCode #703)

- **Difficulty:** Easy
- **Pattern:** Streaming Top-K (Fixed-Size Opposite Heap)
- **Reference:** [LeetCode 703 — Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/)

---

## 1. Problem Statement

You are given an integer `k` and an initial array of integers `nums`. Design a class `KthLargest` that supports:
- `KthLargest(int k, nums)`: Initializes the data structure with `k` and the starting numbers.
- `add(int val)`: Inserts `val` into the stream and returns the **`k`-th largest** element among all numbers seen so far.

**Example:**
- `k = 3`, `nums = [4, 5, 8, 2]`
- `add(3)` -> sorted stream is `[2, 3, 4, 5, 8]` -> 3rd largest is **`4`**
- `add(5)` -> sorted stream is `[2, 3, 4, 5, 5, 8]` -> 3rd largest is **`5`**
- `add(10)` -> sorted stream is `[2, 3, 4, 5, 5, 8, 10]` -> 3rd largest is **`5`**

---

## 2. How to Approach This Problem (Mental Model)

### Brute Force First (Why It's Too Slow)
If you store every incoming number in an array and re-sort it on every `add(val)` call, each call costs $O(N \log N)$ (or $O(N)$ if you insert into a sorted array). When thousands of numbers arrive in a stream, repeatedly shifting or sorting everything wastes huge time.

### The "Aha!" Moment (Why Heap?)
Ask yourself: **Which numbers actually matter for the `k`-th largest?**
- Only the **`k` largest numbers** seen so far!
- Any number smaller than the `k`-th largest can **never** become the `k`-th largest later (because numbers are only *added*, never removed). We can safely throw it away forever.

### Min-Heap vs. Max-Heap Decision Rule
This is the #1 counter-intuitive trick in Heap problems:
- **Trap:** "It asks for the `k`-th *largest*, so I should use a Max-Heap!" -> **Wrong!** If you put the top `k` elements into a Max-Heap, the root is the **1st largest**, not the `k`-th largest. You'd have to pop `k - 1` elements just to peek at the `k`-th largest.
- **Correct Rule (Opposite Heap):** Use a **Min-Heap of size at most `k`**.
  - Inside a group of the `k` largest elements, the **`k`-th largest** is simply the **smallest element of that group**.
  - A Min-Heap keeps that exact boundary element right at the root (`items[1]`) in **$O(1)$** time!
  - Whenever a new element arrives and pushes the heap size to `k + 1`, `extractMin()` immediately evicts the weakest element so only the top `k` survive.

### Step-by-Step Algorithm (Plain English)
1. Store `k` and an empty `MinHeap`.
2. In the constructor, call `add(x)` for every number `x` in the initial `nums` array.
3. In `add(val)`:
   - Insert `val` into the `MinHeap`.
   - If `heap.getSize() > k`, call `heap.extractMin()` to evict the smallest element.
   - Return `heap.getMin()` (the root).

### Key Invariants & Edge Cases
- **Invariant:** After initialization and after every `add`, `heap` contains the exact `min(totalSeen, k)` largest elements, and `heap.getMin()` is the `k`-th largest once at least `k` elements exist.
- **Duplicates:** Duplicates are counted separately (e.g., in `[8, 5, 5]`, the 3rd largest is `5`, not `4`). Our heap naturally keeps duplicate values.
- **Initial array smaller than `k`:** LeetCode guarantees at least `k` elements exist when `add()` returns; calling `add()` in the constructor handles `nums.size() == k - 1` or `0` cleanly without special cases.

---

## 3. Detailed Step-by-Step Trace

Input: `k = 3`, initial `nums = [4, 5, 8, 2]`, followed by `add(3)`, `add(5)`, `add(10)`, `add(9)`, `add(4)`.

| Step | Operation | Action on Min-Heap | Evicted? | Heap Contents (sorted view) | Root (`getMin`) / Return |
| :---: | :--- | :--- | :---: | :--- | :---: |
| Init 1 | `add(4)` | Insert `4` (size 1 <= 3) | — | `[4]` | `4` |
| Init 2 | `add(5)` | Insert `5` (size 2 <= 3) | — | `[4, 5]` | `4` |
| Init 3 | `add(8)` | Insert `8` (size 3 <= 3) | — | `[4, 5, 8]` | `4` |
| Init 4 | `add(2)` | Insert `2` (size 4 > 3) | Pop `2` | `[4, 5, 8]` | `4` |
| Call 1 | `add(3)` | Insert `3` (size 4 > 3) | Pop `3` | `[4, 5, 8]` | **`4`** |
| Call 2 | `add(5)` | Insert `5` (size 4 > 3) | Pop `4` | `[5, 5, 8]` | **`5`** |
| Call 3 | `add(10)` | Insert `10` (size 4 > 3) | Pop `5` | `[5, 8, 10]` | **`5`** |
| Call 4 | `add(9)` | Insert `9` (size 4 > 3) | Pop `5` | `[8, 9, 10]` | **`8`** |
| Call 5 | `add(4)` | Insert `4` (size 4 > 3) | Pop `4` | `[8, 9, 10]` | **`8`** |

Notice how `2`, `3`, and `4` (at the end) are instantly rejected as soon as they hit the root, while `5`, `10`, and `9` push the threshold upward!

---

## 4. Time & Space Complexity

- **Constructor Time:** $O(n \log k)$ — each of the `n` initial elements does at most one insert and one extract on a heap of size at most `k + 1`.
- **`add(val)` Time:** $O(\log k)$ — heap height is $\lfloor \log_2 k \rfloor$, and reading `getMin()` is $O(1)$.
- **Space Complexity:** $O(k)$ — the heap never stores more than `k + 1` elements, regardless of how many millions of numbers arrive in the stream.

---

## 5. Pattern Transfer (Related LeetCode Problems)

Whenever you see **"K-th largest/smallest"** in a stream or static array, reach for the **Opposite Heap of size `k`**:
- **LC #215 — Kth Largest Element in an Array** (static version of this exact problem)
- **LC #347 — Top K Frequent Elements** (same size-`k` Min-Heap, keyed by frequency)
- **LC #973 — K Closest Points to Origin** (mirror version: Max-Heap of size `k` for `k` *smallest* distances)

---

## 6. Implementations

- **Standard C++:** [01-kth-largest-element-in-a-stream.cpp](01-kth-largest-element-in-a-stream.cpp) — custom 1-indexed `MinHeap` backed by `std::vector`.
- **Pure Raw-Array C++:** [01-kth-largest-element-in-a-stream-array.cpp](01-kth-largest-element-in-a-stream-array.cpp) — zero STL containers; uses fixed-size `int items[MAX]` and raw `int nums[], int n`.
