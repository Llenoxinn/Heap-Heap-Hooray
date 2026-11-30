# 05. Sliding Window Median (LeetCode #480)

- **Difficulty:** Hard
- **Pattern:** Two Heaps + Lazy Deletion
- **Reference:** [LeetCode 480 — Sliding Window Median](https://leetcode.com/problems/sliding-window-median/)

---

## 1. Problem Statement

You are given an integer array `nums` and a window size `k`. Slide a window of size `k` from left to right across `nums`, one element at a time, and return an array containing the **median of every window**.

**Example:**
- `nums = [1, 3, -1, -3, 5, 3, 6, 7]`, `k = 3`
- Window medians: **`[1, -1, -1, 3, 5, 6]`**.

---

## 2. How to Approach This Problem (Mental Model)

### Start From LC #295 (Find Median from Data Stream)
You already know how to maintain a running median using **Two Heaps**:
- `lower` (**Max-Heap**) holds the smaller half.
- `upper` (**Min-Heap**) holds the larger half.

### The One New Twist: How Do You REMOVE an Arbitrary Element From a Heap?
A binary heap only supports removing its **root** in $O(\log n)$ — searching inside a heap to delete `nums[i - k]` (the element leaving the left side of the window) would take $O(k)$!

### The "Aha!" Moment (Lazy Deletion + Logical Sizes!)
Instead of digging inside the heap to delete `outVal`:
1. **Mark it as a ghost (tombstone):** Increment `delayed[outVal]++`.
2. **Track *logical* (valid) sizes `lowerSize` and `upperSize`:**
   - If `outVal <= lower.getMax()`, it logically belongs to `lower`, so `lowerSize--`.
   - Otherwise it logically belongs to `upper`, so `upperSize--`.
3. **Prune ghosts ONLY when they reach a root!**
   - `pruneLower()`: while `!lower.isEmpty() && delayed[lower.getMax()] > 0`, pop it and decrement `delayed`.
   - `pruneUpper()`: while `!upper.isEmpty() && delayed[upper.getMin()] > 0`, pop it and decrement `delayed`.
4. **Rebalance using `lowerSize` and `upperSize`** (NOT physical heap sizes!):
   - If `lowerSize > upperSize + 1`, move `lower.extractMax()` -> `upper`, then `pruneLower()`.
   - If `lowerSize < upperSize`, move `upper.extractMin()` -> `lower`, then `pruneUpper()`.

Because we always prune whenever a root is touched or exposed, **`lower.getMax()` and `upper.getMin()` are GUARANTEED to be live (non-deleted) elements** whenever `getMedian()` is called!

### Step-by-Step Algorithm (Plain English)
1. For each index `i` from `0` to `n - 1`:
   - `win.addNum(nums[i])`: insert into `lower` (if `lowerSize == 0 || num <= lower.getMax()`) else `upper`; increment its logical size; call `rebalance()`.
   - If `i >= k`, `win.removeNum(nums[i - k])`: record `delayed[out]++`, decrement the appropriate logical size, prune if `out` was sitting at a root, and call `rebalance()`.
   - If `i >= k - 1`, record `win.getMedian()`.

### Key Invariants & Edge Cases
- **Overflow Trap:** When `k` is even, `lower.getMax() + upper.getMin()` can overflow 32-bit `int` (e.g., two `INT_MAX` values). Always cast to `long long` before adding!
- **Duplicate values:** `delayed` stores a **count** (not a `bool`), so if two `3`s are in the window and one leaves, only one `3` is pruned.
- **Physical vs. logical size:** Never call `lower.getSize()` for balancing — physical heaps may temporarily contain tombstoned ghosts sitting below the root.

---

## 3. Detailed Step-by-Step Trace

Input: `nums = [1, 3, -1, -3, 5, 3, 6, 7]`, `k = 3`

| `i` | Window | Add | Remove (Lazy) | `lower` (logical) | `upper` (logical) | Median |
| :---: | :--- | :---: | :---: | :--- | :--- | :---: |
| 2 | `[1, 3, -1]` | `-1` | — | `[1, -1]` (root `1`) | `[3]` (root `3`) | **`1`** |
| 3 | `[3, -1, -3]` | `-3` | `1` (pruned!) | `[-1, -3]` (root `-1`) | `[3]` (root `3`) | **`-1`** |
| 4 | `[-1, -3, 5]` | `5` | `3` (pruned!) | `[-1, -3]` (root `-1`) | `[5]` (root `5`) | **`-1`** |
| 5 | `[-3, 5, 3]` | `3` | `-1` (pruned!) | `[3, -3]` (root `3`) | `[5]` (root `5`) | **`3`** |
| 6 | `[5, 3, 6]` | `6` | `-3` (ghost in `lower`) | `[5, 3]` (root `5`) | `[6]` (root `6`) | **`5`** |
| 7 | `[3, 6, 7]` | `7` | `5` (pruned!) | `[6, 3]` (root `6`) | `[7]` (root `7`) | **`6`** |

Final Output: **`[1, -1, -1, 3, 5, 6]`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ amortized — every element is inserted once and extracted at most once (either during rebalancing or lazy pruning).
- **Space Complexity:** $O(n)$ — physical heaps and `delayed` table hold at most `n` entries across the run.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #295 — Find Median from Data Stream** (the Two-Heaps foundation without removals)
- **LC #218 — The Skyline Problem** (uses the exact same **Heap + Lazy Deletion** technique!)

---

## 6. Implementations

- **Standard C++:** [05-sliding-window-median.cpp](05-sliding-window-median.cpp) — custom `MaxHeap`, `MinHeap`, and `unordered_map<int, int> delayed`.
- **Pure Raw-Array C++:** [05-sliding-window-median-array.cpp](05-sliding-window-median-array.cpp) — zero STL containers; replaces `unordered_map` with parallel raw arrays `delayedKeys[MAX]` and `delayedCounts[MAX]`.
