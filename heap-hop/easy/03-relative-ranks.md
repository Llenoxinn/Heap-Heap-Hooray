# 03. Relative Ranks (LeetCode #506)

- **Difficulty:** Easy
- **Pattern:** Indexed Ranking via Max-Heap of `(value, originalIndex)`
- **Reference:** [LeetCode 506 — Relative Ranks](https://leetcode.com/problems/relative-ranks/)

---

## 1. Problem Statement

You are given an integer array `score` of length `n`, where `score[i]` is the unique score of the `i`-th athlete. Assign ranks from highest score to lowest:
- 1st place -> `"Gold Medal"`
- 2nd place -> `"Silver Medal"`
- 3rd place -> `"Bronze Medal"`
- 4th place and beyond -> the rank number as a string (`"4"`, `"5"`, ...)

Return an array `answer` where `answer[i]` is the rank of the `i`-th athlete (preserving the original order!).

---

## 2. How to Approach This Problem (Mental Model)

### The Core Challenge
If you just sort `score` directly, you **lose track of which athlete had which score**! You need to order athletes by `score` descending *while remembering each athlete's original index `i`*.

### The "Aha!" Moment (Why Heap?)
Store a small struct `Athlete { int score; int index; }` inside a **Max-Heap** ordered by `score`.
- Every `extractMax()` automatically hands you the next highest-scoring athlete **together with their original index**.
- You simply keep a counter `rank = 1, 2, ..., n` and write the medal/rank straight into `answer[top.index]`!

### Min-Heap vs. Max-Heap Decision Rule
- Rank `1` ("Gold Medal") goes to the **highest** score, rank `2` to the second highest, etc.
- Therefore, a **Max-Heap** naturally pops athletes in exact rank order `1 -> 2 -> 3 -> ... -> n`.

### Step-by-Step Algorithm (Plain English)
1. For every index `i` from `0` to `n - 1`, insert `{score[i], i}` into a `MaxHeap` (compared by `score`).
2. Initialize `rank = 1` and an output array `result` of size `n`.
3. While `!heap.isEmpty()`:
   - Pop `top = heap.extractMax()`.
   - Assign `"Gold Medal"` if `rank == 1`, `"Silver Medal"` if `rank == 2`, `"Bronze Medal"` if `rank == 3`, else `to_string(rank)` into `result[top.index]`.
   - Increment `rank`.
4. Return `result`.

### Key Invariants & Edge Cases
- **All scores are unique** (guaranteed by the problem), so there are no score ties to break.
- **Small arrays (`n < 3`):** Works seamlessly because the `while (!heap.isEmpty())` loop stops after `n` pops (e.g., if `n = 1`, only `"Gold Medal"` is assigned).
- **Raw-Array Trick:** Since pure raw-array C++ avoids `std::string`, the raw-array version stores integer ranks `rankOut[top.index] = rank` and maps `1/2/3` to medal labels when printing.

---

## 3. Detailed Step-by-Step Trace

Input: `score = [10, 3, 8, 9, 4]` (indices `0, 1, 2, 3, 4`)

Inserted pairs into Max-Heap: `(10, 0), (9, 3), (8, 2), (4, 4), (3, 1)`

| Pop # (`rank`) | Extracted `(score, index)` | Label Assigned | `result` Array State |
| :---: | :---: | :--- | :--- |
| 1 | `(10, 0)` | `"Gold Medal"` | `["Gold Medal", _, _, _, _]` |
| 2 | `(9, 3)` | `"Silver Medal"` | `["Gold Medal", _, _, "Silver Medal", _]` |
| 3 | `(8, 2)` | `"Bronze Medal"` | `["Gold Medal", _, "Bronze Medal", "Silver Medal", _]` |
| 4 | `(4, 4)` | `"4"` | `["Gold Medal", _, "Bronze Medal", "Silver Medal", "4"]` |
| 5 | `(3, 1)` | `"5"` | `["Gold Medal", "5", "Bronze Medal", "Silver Medal", "4"]` |

Final Output: `["Gold Medal", "5", "Bronze Medal", "Silver Medal", "4"]`.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(n \log n)$ — `n` insertions and `n` extractions, each costing $O(\log n)$.
- **Space Complexity:** $O(n)$ — for the Max-Heap storing `n` `(score, index)` structs and the output array.

---

## 5. Pattern Transfer (Related LeetCode Problems)

Pairing `(priorityKey, originalIndex)` inside a heap is a classic interview trick that reappears in:
- **LC #1337 — The K Weakest Rows in a Matrix** (`(soldiers, rowIdx)` with tie-breaking)
- **LC #502 — IPO** (storing `(capital, profit)` structs in a custom-keyed heap)
- **LC #1834 — Single-Threaded CPU** (storing `(processingTime, originalIndex)` in a Min-Heap)

---

## 6. Implementations

- **Standard C++:** [03-relative-ranks.cpp](03-relative-ranks.cpp) — custom `MaxHeap` of `Athlete { score, index }` structs.
- **Pure Raw-Array C++:** [03-relative-ranks-array.cpp](03-relative-ranks-array.cpp) — zero STL containers (no `vector`, no `string`); stores numeric ranks in `int ranks[MAX]` and prints medal strings directly.
