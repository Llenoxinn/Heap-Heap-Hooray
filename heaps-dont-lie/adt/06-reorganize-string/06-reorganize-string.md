# 06. Reorganize String — Black-Box ADT (LC #767)

- **LeetCode Problem:** LC #767
- **Difficulty:** Medium
- **Pattern:** Max-Heap + 1-Step Holdback Scheduling (Black-Box ADT)
- **ADT Header:** [`heap_adt.hpp`](../heap_adt.hpp)
- **Reference:** [LeetCode 767 — Reorganize String](https://leetcode.com/problems/reorganize-string/)

---

## Problem Statement

Given a string `s`, rearrange the characters of `s` so that any two adjacent characters are **not the same**. Return any possible rearrangement of `s`, or return `""` if not possible.

### Examples

- `s = "aab"` -> `"aba"`
- `s = "aaab"` -> `""`

---

## Black-Box ADT Contract Used

`reorganizeString<MaxHeapADT>` uses a custom `CharFreqMaxCmp` comparator with [`heap_adt.hpp`](../heap_adt.hpp) through ONLY the public interface:

| Method | Purpose in Solution | Complexity (`BinaryHeap`) | Complexity (`DaryHeap`, $d=4$) |
| :--- | :--- | :---: | :---: |
| `push(CharFreq x)` | Push positive-count chars and re-admit cooled `prev` | $O(\log_2 26) = O(1)$ | $O(\log_4 26) = O(1)$ |
| `pop()` | Extract highest-frequency available character | $O(\log_2 26) = O(1)$ | $O(4 \log_4 26) = O(1)$ |
| `isEmpty()` | Drive scheduling loop until no ready chars remain | $O(1)$ | $O(1)$ |

---

## Step-by-Step Thinking Process

1. **Spot the Trigger:** No two adjacent identical characters -> greedy 1-step cooldown scheduling (`MaxHeapADT` + holdback `prev`).
2. **Design:** Order `CharFreq{count, ch}` by descending `count` (tie-break ascending `ch` for deterministic schedules across heap implementations).
3. **Algorithm Blueprint:**
   - Count `freq[26]`; `push({freq[c], 'a' + c})` for non-zero counts.
   - Hold `prev = {0, '\0'}`.
   - While `!heap.isEmpty()`:
     - Pop `curr = heap.pop()`, append `curr.ch`.
     - If `prev.count > 0`, `heap.push(prev)`.
     - Set `prev = {curr.count - 1, curr.ch}`.
   - Return `res.size() == s.size() ? res : ""`.

---

## Step-by-Step Dry-Run Trace

Input: `s = "vvvlo"`

| Step | `pop()` (`curr`) | Append | `push(prev)`? | New `prev` | `getSize()` After |
| :---: | :---: | :---: | :---: | :---: | :---: |
| 1 | `(3, 'v')` | `'v'` | No | `(2, 'v')` | `2` |
| 2 | `(1, 'l')` | `'l'` | Yes `(2, 'v')` | `(0, 'l')` | `2` |
| 3 | `(2, 'v')` | `'v'` | No | `(1, 'v')` | `1` |
| 4 | `(1, 'o')` | `'o'` | Yes `(1, 'v')` | `(0, 'o')` | `1` |
| 5 | `(1, 'v')` | `'v'` | No | `(0, 'v')` | `0` |

Output: **`"vlvov"`**.

---

## `BinaryHeap` (2-ary) vs. `DaryHeap` (4-ary) Trade-Offs

| Metric | `BinaryHeap<CharFreq, CharFreqMaxCmp>` | `DaryHeap<CharFreq, CharFreqMaxCmp>` |
| :--- | :--- | :--- |
| **Max Heap Size** | $\le 26$ | $\le 26$ |
| **Max Depth** | $\le 5$ levels | $\le 3$ levels (root + 4 children + grandchildren) |
| **Time / Space** | $O(n)$ time, $O(1)$ auxiliary space | $O(n)$ time, $O(1)$ auxiliary space |

---

## Edge Cases

- **Impossible case (`"aaab"`):** `prev` holds `('a', 1)` while `heap.isEmpty()` becomes `true`, so `res.size() == 3 < 4` -> returns `""`.
- **Single character (`"z"`):** Outputs `"z"`.
- **Alphabet tie-break:** Ordering equal counts by smaller `ch` guarantees deterministic output across both `BinaryHeap` and `DaryHeap`.

---

## Implementation

- **Black-Box ADT C++:** [06-reorganize-string.cpp](06-reorganize-string.cpp) — tests `BinaryHeap<CharFreq, CharFreqMaxCmp>` and `DaryHeap<CharFreq, CharFreqMaxCmp>`.
