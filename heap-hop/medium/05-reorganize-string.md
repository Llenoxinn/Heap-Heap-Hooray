# 05. Reorganize String (LeetCode #767)

- **Difficulty:** Medium
- **Pattern:** Greedy Max-Heap with 1-Step Holdback
- **Reference:** [LeetCode 767 — Reorganize String](https://leetcode.com/problems/reorganize-string/)

---

## 1. Problem Statement

Given a string `s` of lowercase English letters, rearrange the characters of `s` so that **no two adjacent characters are the same**. Return any valid rearranged string, or `""` if no valid arrangement exists.

**Examples:**
- `"aab"` -> **`"aba"`**
- `"aaab"` -> **`""`** (impossible: 3 `'a'`s need at least 2 separators, but we only have 1 `'b'`).

---

## 2. How to Approach This Problem (Mental Model)

### Why Greedy Frequency First Works
If one letter appears many times (say `'a'` appears 3 times in `"aaabc"`), you **must** place `'a'` as often as legally possible — every other slot — or you'll run out of separator characters at the end and get forced to place `'a'` next to `'a'`.

### The "Aha!" Moment (1-Step Holdback = Cooldown `n = 1`)
This is the exact cousin of **LC #621 (Task Scheduler)** with cooldown `n = 1`!
- Because cooldown is just `1` step, we don't even need a full queue — a **single variable `prev`** holds the character we just placed!
- On each step:
  1. Pop the **most frequent available** character `cur` from the **Max-Heap** (guaranteed `cur.ch != prev.ch` because `prev` is NOT in the heap!).
  2. Append `cur.ch` to `res` and decrement `cur.freq`.
  3. Now that we've placed a *different* character, `prev` is safe to use again! If `prev.freq > 0`, push `prev` back into the Max-Heap.
  4. Set `prev = cur` (hold `cur` out for the next step).
- When the heap empties, if `res.size() != s.size()`, that means `prev` still had leftover copies that couldn't be separated -> impossible, return `""`!

### Min-Heap vs. Max-Heap Decision Rule
- Always greedily spend the character with the **highest remaining frequency** -> **Max-Heap** of `{ch, freq}`.

### Step-by-Step Algorithm (Plain English)
1. Count the 26 lowercase letter frequencies in `s`.
2. Push all `{ch, freq}` with `freq > 0` into a `MaxHeap` keyed by `freq`.
3. Set `prev = {'#', 0}` and `res = ""`.
4. While `!heap.isEmpty()`:
   - `cur = heap.extractMax()`
   - Append `cur.ch` to `res`; `cur.freq--`.
   - If `prev.freq > 0`, `heap.insert(prev)`.
   - `prev = cur`.
5. If `res.size() != s.size()`, return `""`; else return `res`.

### Key Invariants & Edge Cases
- **No-adjacent invariant:** `prev` is always the last character appended to `res`, and `prev` is never inside the heap during `extractMax()`, so it is mathematically impossible to append the same character twice in a row.
- **Impossibility detection:** Happens automatically when the heap becomes empty while `prev.freq > 0` (e.g., `"aaab"` ends with `res = "ab"` of length 2 != 4 -> returns `""`).

---

## 3. Detailed Step-by-Step Trace

### Valid Case: `s = "vvvlo"` -> counts `v: 3, l: 1, o: 1`

| Step | Pop `cur` | `res` After Append | Re-Insert `prev`? | New `prev` | Heap After Step |
| :---: | :---: | :--- | :---: | :---: | :--- |
| 1 | `(v, 3)` | `"v"` | No (`prev` empty) | `(v, 2)` | `(l, 1), (o, 1)` |
| 2 | `(l, 1)` | `"vl"` | Push `(v, 2)` | `(l, 0)` | `(v, 2), (o, 1)` |
| 3 | `(v, 2)` | `"vlv"` | No (`prev.freq == 0`) | `(v, 1)` | `(o, 1)` |
| 4 | `(o, 1)` | `"vlvo"` | Push `(v, 1)` | `(o, 0)` | `(v, 1)` |
| 5 | `(v, 1)` | `"vlvov"` | No | `(v, 0)` | `[]` |

Length `5 == 5` -> returns **`"vlvov"`**.

### Impossible Case: `s = "aaab"` -> counts `a: 3, b: 1`
1. Pop `(a, 3)` -> `res = "a"`, `prev = (a, 2)`, heap `[(b, 1)]`.
2. Pop `(b, 1)` -> `res = "ab"`, push `(a, 2)`, `prev = (b, 0)`, heap `[(a, 2)]`.
3. Pop `(a, 2)` -> `res = "aba"`, `prev = (a, 1)`, heap `[]`.
4. Heap is empty, `res.size() = 3 != 4` -> returns **`""`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(n \log 26) = O(n)$ — each character is popped and pushed at most once on a heap of size $\le 26$.
- **Space Complexity:** $O(1)$ auxiliary space (26-element frequency array + heap of size $\le 26$), plus $O(n)$ for the output string.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #621 — Task Scheduler** (generalizes 1-step holdback to an `n`-step cooldown queue)
- **LC #1405 — Longest Happy String** (same greedy Max-Heap, checking if the last 2 chars match before holding back)

---

## 6. Implementations

- **Standard C++:** [05-reorganize-string.cpp](05-reorganize-string.cpp) — custom `MaxHeap` of `CharFreq { ch, freq }`.
- **Pure Raw-Array C++:** [05-reorganize-string-array.cpp](05-reorganize-string-array.cpp) — zero STL containers (no `string`, no `vector`); writes into a null-terminated `char out[]` buffer.
