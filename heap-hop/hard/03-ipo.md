# 03. IPO (LeetCode #502)

- **Difficulty:** Hard
- **Pattern:** Dual-Heap Greedy (Min-Heap by Capital + Max-Heap by Profit)
- **Reference:** [LeetCode 502 — IPO](https://leetcode.com/problems/ipo/)

---

## 1. Problem Statement

You start with initial capital `w` and can finish **at most `k` distinct projects**. Project `i` requires at least `capital[i]` to start (you don't spend it — it's just a minimum threshold) and gives you pure profit `profits[i]` added to `w`. Return the **maximum total capital** you can achieve.

**Example:**
- `k = 2, w = 0, profits = [1, 2, 3], capital = [0, 1, 1]`
- Round 1 (`w = 0`): only project 0 (`cap=0, profit=1`) is affordable -> `w = 0 + 1 = 1`.
- Round 2 (`w = 1`): projects 1 (`profit=2`) and 2 (`profit=3`) unlock -> pick project 2 -> `w = 1 + 3 =` **`4`**.

---

## 2. How to Approach This Problem (Mental Model)

### Why You Need TWO Priority Criteria
Notice that every project has **two different constraints pulling in opposite directions**:
1. **Unlocking constraint (feasibility):** We want projects with the **SMALLEST `capital[i]`** first so we can afford them as `w` grows.
2. **Selection constraint (greediness):** Among all projects we can *already afford* (`capital[i] <= w`), we want the project with the **LARGEST `profits[i]`** because profits are pure gain and `w` only ever increases!

### The "Aha!" Moment (Two Heaps: Locked Queue + Available Pool!)
Put the two jobs into two specialized heaps:
1. **`locked` (Min-Heap ordered by `capital`):** Holds projects you can't afford yet, with the *cheapest* project to unlock right at the root.
2. **`available` (Max-Heap ordered by `profit`):** Holds profits of all projects whose `capital <= w`, with the *most profitable* project right at the root!

Because `w` only ever **increases** (profits are non-negative), once a project moves from `locked` to `available`, it stays affordable forever — each project moves **at most once**!

### Min-Heap vs. Max-Heap Decision Rule
- `locked` needs the **minimum** required capital -> **Min-Heap** of `{capital, profit}`.
- `available` needs the **maximum** profit -> **Max-Heap** of `profit`.

### Step-by-Step Algorithm (Plain English)
1. Push all `n` projects `{capital[i], profits[i]}` into `locked` (`CapitalMinHeap`).
2. Create an empty `available` (`ProfitMaxHeap`).
3. Repeat `k` times:
   - While `!locked.isEmpty() && locked.getMin().capital <= w`:
     - Move `locked.extractMin().profit` into `available`.
   - If `available.isEmpty()`, no project is affordable -> `break` early!
   - Otherwise, `w += available.extractMax()`.
4. Return `w`.

### Key Invariants & Edge Cases
- **Cannot afford any project:** `available.isEmpty()` breaks immediately and returns current `w`.
- **`k > n`:** Once all `n` projects are completed, `available` becomes empty and the loop exits cleanly.
- **Zero-profit projects:** Still safe; `w` doesn't shrink.

---

## 3. Detailed Step-by-Step Trace

Input: `k = 2, w = 0`, projects `(cap, prof)`: `(0, 1)`, `(1, 2)`, `(1, 3)`

Initial `locked` (Min-Heap by `cap`): `[(0, 1), (1, 2), (1, 3)]`, `available`: `[]`

| Round | Current `w` | Unlocked (`cap <= w`) | `available` (Max-Heap) | Picked Profit | New `w` |
| :---: | :---: | :--- | :--- | :---: | :---: |
| 1 | `0` | `(0, 1)` | `[1]` | `1` | `1` |
| 2 | `1` | `(1, 2)`, `(1, 3)` | `[3, 2]` | `3` | **`4`** |

Completed `k = 2` rounds -> return **`4`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O((n + k) \log n)$
  - Building `locked`: $O(n \log n)$.
  - Across all `k` rounds combined, every project is popped from `locked` and inserted into `available` **at most once** ($O(n \log n)$ total), and `available.extractMax()` runs at most `k` times ($O(k \log n)$).
- **Space Complexity:** $O(n)$ across both heaps.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #1834 — Single-Threaded CPU** (same 2-phase unlock-then-pick pattern: sort/Min-Heap by `enqueueTime`, then Min-Heap by `(processingTime, index)`)
- **LC #857 — Minimum Cost to Hire K Workers** (sort by ratio, then Max-Heap of quality)
- **LC #295 — Find Median from Data Stream** (another classic Dual-Heap design)

---

## 6. Implementations

- **Standard C++:** [03-ipo.cpp](03-ipo.cpp) — custom `CapitalMinHeap` + `ProfitMaxHeap` backed by `std::vector`.
- **Pure Raw-Array C++:** [03-ipo-array.cpp](03-ipo-array.cpp) — zero STL containers; both heaps use fixed-size raw arrays `items[MAX]`.
