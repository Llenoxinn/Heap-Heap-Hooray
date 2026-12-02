# 07. Relative Ranks (LC #506)

- **LeetCode Problem:** LC #506
- **Difficulty:** Easy
- **Pattern:** Indexed Max-Heap Ranking / Direct-Address Score Bucket
- **Reference:** [LeetCode 506 — Relative Ranks](https://leetcode.com/problems/relative-ranks/)

---

## Problem Statement

You are given an integer array `score` of size `n`, where `score[i]` is the score of the `i`-th athlete in a competition. All the scores are guaranteed to be **unique**.

The athletes are placed based on their scores, where the `1`-st place athlete has the highest score, the `2`-nd place athlete has the `2`-nd highest score, and so on. The placement of each athlete determines their rank:
- The `1`-st place athlete's rank is `"Gold Medal"`.
- The `2`-nd place athlete's rank is `"Silver Medal"`.
- The `3`-rd place athlete's rank is `"Bronze Medal"`.
- For the `4`-th place to the `n`-th place athlete, their rank is their placement number (i.e., the `x`-th place athlete's rank is `"x"`).

Return an array `answer` of size `n` where `answer[i]` is the rank of the `i`-th athlete.

### Examples

- **Example 1:** `score = [5, 4, 3, 2, 1]` -> Output: `["Gold Medal", "Silver Medal", "Bronze Medal", "4", "5"]`
- **Example 2:** `score = [10, 3, 8, 9, 4]` -> Output: `["Gold Medal", "5", "Bronze Medal", "Silver Medal", "4"]`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- We need to process items in **descending order of score** while remembering **each item's original array index** so the output can be written back to `answer[idx]`.
- That is the classic **Indexed Max-Heap** trigger (`(score, index)`).

### 2. Brute Force Bottleneck
- Repeatedly scanning `score` for the largest unranked athlete takes $O(n^2)$ time.
- Sorting `(score, index)` pairs or using a `MaxHeap` reduces ranking to $O(n \log n)$.

### 3. Data Structure Design
- **Custom Max-Heap of `Athlete{int score; int idx;}`:** Ordering by `score` keeps the unranked athlete with the highest score at `items[1]`. Popping one by one produces rank `1, 2, ..., n`.
- **Direct-Address Score Bucket (`scoreToIdx[0..maxScore]`):** Since all scores are unique and non-negative, when `maxScore` is small ($M \le 10^6$), storing `scoreToIdx[score[i]] = i` (with `-1` for absent scores) lets us sweep `s` from `maxScore` down to `0` in $O(n + M)$ without any $O(\log n)$ comparisons!

### 4. Algorithm Blueprint

#### Approach A: Custom Indexed Max-Heap
1. Push `{score[i], i}` for `i = 0 .. n - 1` into a 1-indexed `MaxHeap`.
2. Initialize `rank = 1`.
3. While `!heap.isEmpty()`:
   - Pop `Athlete top = heap.extractMax()`.
   - Assign `"Gold Medal"` (`rank == 1`), `"Silver Medal"` (`rank == 2`), `"Bronze Medal"` (`rank == 3`), or `intToString(rank)` to `answer[top.idx]`.
   - Increment `rank`.
4. Return `answer`.

#### Approach B: Direct-Address Bucket Sweep (Optimal for Bounded Unique Non-Negative Scores)
1. Find `maxScore = max(score)`.
2. Allocate `scoreToIdx[maxScore + 1]` initialized to `-1`, and set `scoreToIdx[score[i]] = i`.
3. Sweep `s` from `maxScore` down to `0`:
   - If `scoreToIdx[s] != -1`: assign `rank++` label directly to `answer[scoreToIdx[s]]`.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | Custom `MaxHeap` of `(score, idx)` | Direct-Address Score Bucket |
| :--- | :--- | :--- |
| **Time Complexity** | $O(n \log n)$ | **$O(n + M)$** ($M = \max(\text{score})$) |
| **Space Complexity** | **$O(n)$** | $O(M)$ |
| **When Best** | Sparse / huge scores (e.g., $M = 10^9$) or floating scores | Dense / bounded integer scores ($M \le 10^6$) |
| **Key Trade-Off** | Never wastes memory on score gaps | Eliminates sorting/heap $\log n$ factor when $M$ is small |

---

## Step-by-Step Dry-Run Trace

Input: `score = [10, 3, 8, 9, 4]`

### Indexed Max-Heap Extraction Trace
Initial pairs pushed: `(10, 0), (3, 1), (8, 2), (9, 3), (4, 4)`

| Extract Step (`rank`) | Popped `(score, idx)` | Label Assigned | `answer` Snapshot |
| :---: | :---: | :---: | :--- |
| `1` | `(10, idx=0)` | `"Gold Medal"` | `["Gold Medal", _, _, _, _]` |
| `2` | `(9, idx=3)` | `"Silver Medal"` | `["Gold Medal", _, _, "Silver Medal", _]` |
| `3` | `(8, idx=2)` | `"Bronze Medal"` | `["Gold Medal", _, "Bronze Medal", "Silver Medal", _]` |
| `4` | `(4, idx=4)` | `"4"` | `["Gold Medal", _, "Bronze Medal", "Silver Medal", "4"]` |
| `5` | `(3, idx=1)` | `"5"` | `["Gold Medal", "5", "Bronze Medal", "Silver Medal", "4"]` |

---

## Edge Cases & Common Pitfalls

- **Fewer than 3 athletes (`n = 1` or `n = 2`):** Only `"Gold Medal"` (and `"Silver Medal"`) are assigned; do not assume 3 athletes exist.
- **Score equals `0`:** Loop boundary in Bucket Sweep must go down to `s >= 0` (not `s > 0`), otherwise an athlete with `score = 0` gets skipped!
- **Large `maxScore`:** Guard the bucket solution with a practical threshold (e.g., `maxScore > 200000`) and fall back to the `MaxHeap` to prevent excessive memory allocation.

---

## Implementations & Comparison

- **Standard C++:** [07-relative-ranks.cpp](07-relative-ranks.cpp) — custom `MaxHeap` + Direct-Address Bucket comparison.
- **Pure Raw-Array C++:** [07-relative-ranks-array.cpp](07-relative-ranks-array.cpp) — zero STL containers or `std::string`; formats labels directly into `char[MAX][20]`.

---

## Time & Space Complexity

- **Max-Heap Approach:** $O(n \log n)$ time (heap construction + $n$ extractions), $O(n)$ space.
- **Direct-Address Bucket Approach:** $O(n + M)$ time where $M = \max(\text{score})$, $O(M)$ auxiliary space.
