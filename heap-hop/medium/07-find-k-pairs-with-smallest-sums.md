# 07. Find K Pairs with Smallest Sums (LeetCode #373)

- **Difficulty:** Medium
- **Pattern:** Implicit K-Way Merge Min-Heap Frontier
- **Reference:** [LeetCode 373 — Find K Pairs with Smallest Sums](https://leetcode.com/problems/find-k-pairs-with-smallest-sums/)

---

## 1. Problem Statement

You are given two integer arrays `nums1` and `nums2` sorted in **non-decreasing order**, and an integer `k`. A pair `(u, v)` consists of one element from `nums1` and one element from `nums2`. Return the **`k` pairs with the smallest sums**.

**Example:**
- `nums1 = [1, 7, 11]`, `nums2 = [2, 4, 6]`, `k = 3`
- Smallest pairs: **`[[1, 2], [1, 4], [1, 6]]`** (sums `3, 5, 7`).

---

## 2. How to Approach This Problem (Mental Model)

### Brute Force First (Why It Blows Up)
Generating all $n_1 \times n_2$ pairs and sorting takes $O(n_1 n_2 \log(n_1 n_2))$. If both arrays have length $10^5$, there are $10^{10}$ pairs — way too slow and out of memory!

### The "Aha!" Moment (It's a Hidden Sorted Matrix — Same as LC #378!)
Imagine writing out the sum table where cell `(i, j) = nums1[i] + nums2[j]`:
```text
        nums2:   2    4    6
nums1:
  1            [ 3,   5,   7 ]   <-- Row 0 (sorted!)
  7            [ 9,  11,  13 ]   <-- Row 1 (sorted!)
 11            [13,  15,  17 ]   <-- Row 2 (sorted!)
```
Every row is sorted! And you **never even have to build this matrix** — you compute `nums1[i] + nums2[j]` on the fly!
- Seed a **Min-Heap** with column `0` of the first `min(n1, k)` rows: `(nums1[i] + nums2[0], i, 0)`.
- Each time you pop `(sum, i, j)`, emit `[nums1[i], nums2[j]]`, and advance that row rightward by pushing `(nums1[i] + nums2[j + 1], i, j + 1)`!
- **Why no `visited` set is needed:** Unlike BFS that expands both `(i+1, j)` and `(i, j+1)` (which hits `(i+1, j+1)` twice!), seeding column `0` and only advancing `j -> j + 1` guarantees every `(i, j)` pair is visited **at most once**!

### Min-Heap vs. Max-Heap Decision Rule
- We want to extract pairs in **smallest-sum-first** order -> **Min-Heap** of `PairNode { sum, i, j }`.

### Step-by-Step Algorithm (Plain English)
1. If `n1 == 0`, `n2 == 0`, or `k == 0`, return empty.
2. Seed `MinHeap` with `{nums1[i] + nums2[0], i, 0}` for `i = 0 .. min(n1, k) - 1`.
3. While `!heap.isEmpty()` and `ans.size() < k`:
   - `cur = heap.extractMin()`
   - Append `[nums1[cur.i], nums2[cur.j]]` to `ans`.
   - If `cur.j + 1 < n2`, insert `{nums1[cur.i] + nums2[cur.j + 1], cur.i, cur.j + 1}`.
4. Return `ans`.

### Key Invariants & Edge Cases
- **`k` larger than total pairs (`n1 * n2`):** The `!heap.isEmpty()` guard cleanly stops once all pairs are emitted.
- **Duplicates in `nums1` or `nums2`:** Handled cleanly because pairs are identified by indices `(i, j)`, not values.

---

## 3. Detailed Step-by-Step Trace

Input: `nums1 = [1, 7, 11]`, `nums2 = [2, 4, 6]`, `k = 3`

Initial Min-Heap: `(3, i=0, j=0)`, `(9, i=1, j=0)`, `(13, i=2, j=0)`

| Pop # | Extracted `(sum, i, j)` | Emitted Pair `[nums1[i], nums2[j]]` | Push `(i, j+1)` | Min-Heap After Step |
| :---: | :---: | :---: | :---: | :--- |
| 1 | `(3, 0, 0)` | **`[1, 2]`** | `(5, 0, 1)` | `(5,0,1), (9,1,0), (13,2,0)` |
| 2 | `(5, 0, 1)` | **`[1, 4]`** | `(7, 0, 2)` | `(7,0,2), (9,1,0), (13,2,0)` |
| 3 | `(7, 0, 2)` | **`[1, 6]`** | *(j+1 == 3, none)* | `(9,1,0), (13,2,0)` |

Reached `k = 3` pairs -> return **`[[1, 2], [1, 4], [1, 6]]`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O((m + k) \log m)$ where $m = \min(n_1, k)$ — independent of $n_2$!
- **Space Complexity:** $O(\min(n_1, k))$ for the Min-Heap.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #378 — Kth Smallest Element in a Sorted Matrix** (explicit 2D version of this exact technique)
- **LC #23 — Merge k Sorted Lists** (explicit K-way merge)
- **LC #786 — K-th Smallest Prime Fraction** (same implicit K-way merge on fractions `arr[i] / arr[j]`)

---

## 6. Implementations

- **Standard C++:** [07-find-k-pairs-with-smallest-sums.cpp](07-find-k-pairs-with-smallest-sums.cpp) — custom `MinHeap` of `PairNode { sum, i, j }`.
- **Pure Raw-Array C++:** [07-find-k-pairs-with-smallest-sums-array.cpp](07-find-k-pairs-with-smallest-sums-array.cpp) — zero STL containers; fills `PairOut out[MAX]`.
