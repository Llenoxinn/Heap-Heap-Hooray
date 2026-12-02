# 18. Reorganize String (LC #767)

- **LeetCode Problem:** LC #767
- **Difficulty:** Medium
- **Pattern:** Max-Heap + 1-Step Holdback / Even-Odd Index Interleaving
- **Reference:** [LeetCode 767 — Reorganize String](https://leetcode.com/problems/reorganize-string/)

---

## Problem Statement

Given a string `s`, rearrange the characters of `s` so that any two adjacent characters are **not the same**.

Return any possible rearrangement of `s` or return `""` if not possible.

### Examples

- **Example 1:** `s = "aab"` -> Output: `"aba"`
- **Example 2:** `s = "aaab"` -> Output: `""` (since `a` occurs 3 times and `(4 + 1) / 2 = 2`)

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrases: *"no two adjacent characters are the same"*, *"rearrange characters"*.
- Notice this is the exact special case of **Task Scheduler (LC #621)** with cooldown `n = 1`!
- Whenever placing a character locks it out for 1 step, greedily placing the **most frequent available character** prevents running out of separator characters at the end.

### 2. Brute Force Bottleneck
- Generating permutations and checking adjacency takes $O(n! \cdot n)$ time.

### 3. Data Structure Design
- **Frequency Array (`freq[26]`):** Count each lowercase letter `'a'..'z'`.
- **Approach A (`MaxHeap` + 1-Step Holdback):**
  - Store `{count, ch}` in a 1-indexed `MaxHeap`.
  - Keep a single holdback variable `prev` (representing the character just placed on the previous index).
  - Each step: pop top `curr`, append `curr.ch`, re-insert `prev` if `prev.count > 0`, and set `prev = {curr.count - 1, curr.ch}`.
  - If `result.size() != s.size()` at the end, return `""`.
- **Approach B ($O(n)$ Even/Odd Index Interleaving):**
  - Feasibility condition: a character can avoid touching itself if and only if `maxFreq <= (n + 1) / 2` (the number of even slots `0, 2, 4, ...`).
  - Place `maxChar` at indices `0, 2, 4, ...` first, then fill all remaining characters continuing through the remaining even indices and wrapping once to odd indices `1, 3, 5, ...`.
  - Because no single character occurs more than `(n + 1) / 2` times, even slots hold at most half-rounded-up occurrences and wrapping from even to odd never lands two identical characters adjacent!

### 4. Algorithm Blueprint

#### Approach A: Max-Heap + 1-Step Holdback
1. Count `freq[26]`; push all `(freq[c], 'a' + c)` with `freq[c] > 0` into `MaxHeap`.
2. Initialize `CharFreq prev = {0, '\0'}` and empty output `res`.
3. While `!heap.isEmpty()`:
   - Pop `curr = heap.extractMax()`.
   - Append `curr.ch` to `res`.
   - If `prev.count > 0`, `heap.insert(prev)`.
   - Set `prev = {curr.count - 1, curr.ch}`.
4. If `(int)res.size() != (int)s.size()`, return `""`; else return `res`.

#### Approach B: Even/Odd Index Interleaving (Fastest Optimal)
1. Count `freq[26]` and find `maxFreq` and `maxIdx`.
2. If `maxFreq > (n + 1) / 2`, return `""`.
3. Allocate output of length `n` and start `writeIdx = 0`.
4. While `freq[maxIdx] > 0`: write `'a' + maxIdx` at `res[writeIdx]`, `writeIdx += 2`, `freq[maxIdx]--`.
5. For `c = 0 .. 25`:
   - While `freq[c] > 0`:
     - If `writeIdx >= n`, reset `writeIdx = 1` (wrap to odd indices once).
     - Write `'a' + c` at `res[writeIdx]`, `writeIdx += 2`, `freq[c]--`.
6. Return `res`.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | `MaxHeap` + 1-Step Holdback | Even/Odd Index Interleaving |
| :--- | :--- | :--- |
| **Time Complexity** | $O(n \log 26) = O(n)$ | **Strict $O(n)$** (zero heap percolations) |
| **Auxiliary Space** | $O(1)$ (`freq[26]` + heap size <= 26) | **$O(1)$** (`freq[26]` only) |
| **Alphabet Generalization** | Easily extends to general cooldown `k` (`LC #358`) | Specialized to `k = 2` (no adjacent equal chars) |
| **Key Trade-Off** | Same `Holdback` template solves general `k`-apart tasks | Fastest possible inner loop & immediate feasibility check |

---

## Step-by-Step Dry-Run Trace

Input: `s = "vvvlo"` -> `n = 5`, `freq`: `v: 3, l: 1, o: 1`

### Max-Heap + Holdback Trace
| Step | Pop `curr` | Output `res` | Re-insert `prev`? | New `prev` | Heap After |
| :---: | :---: | :--- | :--- | :---: | :--- |
| 1 | `(3, 'v')` | `"v"` | No (`0`) | `(2, 'v')` | `[(1, 'l'), (1, 'o')]` |
| 2 | `(1, 'l')` | `"vl"` | Yes `(2, 'v')` | `(0, 'l')` | `[(2, 'v'), (1, 'o')]` |
| 3 | `(2, 'v')` | `"vlv"` | No (`0`) | `(1, 'v')` | `[(1, 'o')]` |
| 4 | `(1, 'o')` | `"vlvo"` | Yes `(1, 'v')` | `(0, 'o')` | `[(1, 'v')]` |
| 5 | `(1, 'v')` | `"vlvov"` | No (`0`) | `(0, 'v')` | `[]` |

Result: `"vlvov"` (length `5 == n`, no adjacent equal chars!).

### Even/Odd Interleaving Trace
`maxFreq = 3 <= (5 + 1) / 2 = 3`:
- Place `'v'` at `0, 2, 4`: `"v _ v _ v"` (`writeIdx` becomes `6 >= 5`, wraps to `1`).
- Place `'l'` at `1`, `'o'` at `3`: **`"vlvov"`**.

---

## Edge Cases & Common Pitfalls

- **Impossible input (`"aaab"`):** In Heap approach, `prev` holds `('a', 1)` while `heap` becomes empty, so `res` has length `3 < 4`. Always check `res.size() == s.size()`.
- **Must place `maxChar` FIRST in Interleaving:** If you place `'b'` at `0` before `'a'` when `s = "baa"`, `'a'` lands at `2` and wraps to `1` -> `"baa"` (broken!). Always empty `maxIdx` before scanning `0..25`.
- **Single character (`"z"`):** `(1 + 1) / 2 = 1 >= 1`, returns `"z"`.

---

## Implementations & Comparison

- **Standard C++:** [18-reorganize-string.cpp](18-reorganize-string.cpp) — custom `MaxHeap` + Holdback vs. $O(n)$ Even/Odd Interleaving + validity verifier.
- **Pure Raw-Array C++:** [18-reorganize-string-array.cpp](18-reorganize-string-array.cpp) — raw `char[]` strings, zero STL containers.

---

## Time & Space Complexity

- **Max-Heap + Holdback:** $O(n \log 26) = O(n)$ time, $O(1)$ auxiliary space (excluding output string).
- **Even/Odd Interleaving:** $O(n)$ time, $O(1)$ auxiliary space (excluding output string).
