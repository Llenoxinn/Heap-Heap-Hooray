# 04. Smallest Range Covering Elements from K Lists (LeetCode #632)

- **Difficulty:** Hard
- **Pattern:** K-Way Merge Min-Heap + Running Maximum
- **Reference:** [LeetCode 632 — Smallest Range Covering Elements from K Lists](https://leetcode.com/problems/smallest-range-covering-elements-from-k-lists/)

---

## 1. Problem Statement

You are given `k` lists of sorted integers in non-decreasing order. Find the **smallest interval `[a, b]`** that includes **at least one number from each of the `k` lists**.
- `[a, b]` is smaller than `[c, d]` if `b - a < d - c`, OR (`b - a == d - c` and `a < c`).

**Example:**
- `nums = [[4, 10, 15, 24, 26], [0, 9, 12, 20], [5, 18, 22, 30]]`
- Smallest range: **`[20, 24]`** (contains `24` from list 0, `20` from list 1, `22` from list 2).

---

## 2. How to Approach This Problem (Mental Model)

### The "Aha!" Moment (A K-Element Window Where You MUST Advance the Minimum!)
Suppose you pick **exactly one element from each of the `k` lists**.
- Let `currMin` be the smallest of those `k` chosen elements, and `currMax` be the largest.
- Then the interval `[currMin, currMax]` is **guaranteed** to cover all `k` lists!
- Now ask: **How could you possibly make `[currMin, currMax]` narrower?**
  - Since every list is sorted ascending, advancing any list that is *not* holding `currMin` can only keep `currMin` the same and make `currMax` **larger or equal** — that can NEVER shrink the interval!
  - The **ONLY** move that can ever shrink `[currMin, currMax]` is to **advance the list that currently holds `currMin`** (moving the left endpoint rightward)!
- As soon as the list holding `currMin` runs out of elements, **stop immediately** — no smaller left endpoint can ever cover that exhausted list!

### Min-Heap vs. Max-Heap Decision Rule
- We need to repeatedly find and replace the **minimum** among the `k` active elements -> **Min-Heap** of size `k` storing `{val, listIdx, elemIdx}`.
- Do we need a second heap for `currMax`? **No!** Values only ever increase as we advance forward, so a single integer `currMax = max(currMax, nextVal)` tracks the maximum in **$O(1)$**!

### Step-by-Step Algorithm (Plain English)
1. Seed a `MinHeap` with `{nums[i][0], i, 0}` for `i = 0 .. k - 1`, tracking `currMax = max(nums[i][0])`.
2. Initialize `bestL`, `bestR`, `hasBest = false`.
3. Loop forever:
   - Pop `minNode = heap.extractMin()`.
   - Current valid range is `[minNode.val, currMax]`. Update `(bestL, bestR)` if it's narrower (or same width with smaller left endpoint).
   - Let `nextIdx = minNode.elemIdx + 1`.
   - If `nextIdx >= nums[minNode.listIdx].size()`, **break** (this list is exhausted).
   - Push `{nums[minNode.listIdx][nextIdx], minNode.listIdx, nextIdx}` into the heap and update `currMax = max(currMax, nextVal)`.
4. Return `[bestL, bestR]`.

### Key Invariants & Edge Cases
- **Invariant:** The heap always holds exactly `k` elements — 1 from each list — until a list runs out.
- **Negative numbers:** Never initialize `currMax = 0` or `bestR = INT_MAX` carelessly; initialize `currMax = nums[0][0]` and use a `bool hasBest` flag so negative ranges work 100% safely!

---

## 3. Detailed Step-by-Step Trace

Input: `L0 = [4, 10, 15, 24, 26]`, `L1 = [0, 9, 12, 20]`, `L2 = [5, 18, 22, 30]`

| Step | Active Frontier (sorted) | `[currMin, currMax]` | Width | Best So Far | Advance Min List |
| :---: | :--- | :---: | :---: | :---: | :--- |
| 1 | `0(L1), 4(L0), 5(L2)` | `[0, 5]` | `5` | `[0, 5]` | `L1: 0 -> 9` |
| 2 | `4(L0), 5(L2), 9(L1)` | `[4, 9]` | `5` | `[0, 5]` | `L0: 4 -> 10` |
| 3 | `5(L2), 9(L1), 10(L0)` | `[5, 10]` | `5` | `[0, 5]` | `L2: 5 -> 18` |
| 4 | `9(L1), 10(L0), 18(L2)` | `[9, 18]` | `9` | `[0, 5]` | `L1: 9 -> 12` |
| 5 | `10(L0), 12(L1), 18(L2)` | `[10, 18]` | `8` | `[0, 5]` | `L0: 10 -> 15` |
| 6 | `12(L1), 15(L0), 18(L2)` | `[12, 18]` | `6` | `[0, 5]` | `L1: 12 -> 20` |
| 7 | `15(L0), 18(L2), 20(L1)` | `[15, 20]` | `5` | `[0, 5]` | `L0: 15 -> 24` |
| 8 | `18(L2), 20(L1), 24(L0)` | `[18, 24]` | `6` | `[0, 5]` | `L2: 18 -> 22` |
| 9 | `20(L1), 22(L2), 24(L0)` | **`[20, 24]`** | **`4`** | **`[20, 24]`** | `L1` exhausted -> **Stop!** |

Final Answer: **`[20, 24]`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(N \log k)$ where $N$ is the total number of elements across all `k` lists.
- **Space Complexity:** $O(k)$ for the Min-Heap.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #23 — Merge k Sorted Lists** (the exact same K-way Min-Heap frontier)
- **LC #378 — Kth Smallest Element in a Sorted Matrix** (same frontier across matrix rows)
- **LC #76 — Minimum Window Substring** (sliding-window cousin of "smallest range covering all targets")

---

## 6. Implementations

- **Standard C++:** [04-smallest-range-covering-elements-from-k-lists.cpp](04-smallest-range-covering-elements-from-k-lists.cpp) — custom `MinHeap` of `ListNodeItem`.
- **Pure Raw-Array C++:** [04-smallest-range-covering-elements-from-k-lists-array.cpp](04-smallest-range-covering-elements-from-k-lists-array.cpp) — zero STL containers; operates on `int lists[][10]` and `int sizes[]`.
