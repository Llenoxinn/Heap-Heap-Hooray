# 04. Task Scheduler (LeetCode #621)

- **Difficulty:** Medium
- **Pattern:** Greedy Max-Heap + Cooldown Queue
- **Reference:** [LeetCode 621 — Task Scheduler](https://leetcode.com/problems/task-scheduler/)

---

## 1. Problem Statement

You are given an array of CPU `tasks` labeled `'A'` to `'Z'` and a non-negative integer cooldown `n`. Each CPU cycle runs **1 task** or stays **idle**. Identical tasks must be separated by **at least `n` cycles** (e.g., if `n = 2` and `'A'` runs at `t = 1`, the earliest `'A'` can run again is `t = 4`). Return the **minimum total cycles** needed to finish all tasks.

**Example:**
- `tasks = ['A', 'A', 'A', 'B', 'B', 'B']`, `n = 2` -> `A -> B -> idle -> A -> B -> idle -> A -> B` -> **`8`** cycles.

---

## 2. How to Approach This Problem (Mental Model)

### Why Greedy Order Matters
Suppose you have `3 A`s and `1 B` with cooldown `n = 2`.
- If you lazily run `B` first, you're left with `A _ _ A _ _ A` = 8 cycles.
- If you run the **most frequent available task (`A`) first**, you start `A`'s cooldown clock as early as possible and pack `B` into `A`'s gap: `A B _ A _ _ A` = 7 cycles!

### The "Aha!" Moment (Why Max-Heap + Queue?)
Notice two separate needs at every time tick `time`:
1. **Among all currently READY tasks**, which one should run? The one with the **highest remaining count** -> **Max-Heap**!
2. **Among tasks currently on COOLDOWN**, which one wakes up first? Because every task has the **same** cooldown duration `n`, a task put on cooldown earlier always wakes up earlier -> a simple **FIFO Queue** of `(remainingCount, readyTime)`!

*(Bonus insight: we don't even need to store the task letters `'A'..'Z'` inside the heap — only their remaining counts matter!)*

### Min-Heap vs. Max-Heap Decision Rule
- Always schedule the ready task with the **maximum** remaining count -> **Max-Heap**.

### Step-by-Step Algorithm (Plain English)
1. Count the frequency of each letter `'A'..'Z'`. Push every non-zero frequency into a `MaxHeap` (`ready`).
2. Initialize an empty FIFO queue `cooldown` storing `{remaining, readyTime}`, and set `time = 0`.
3. While `!ready.isEmpty()` OR `!cooldown.isEmpty()`:
   - `time++` (advance 1 CPU cycle).
   - If `!ready.isEmpty()`:
     - Pop `cnt = ready.extractMax() - 1`.
     - If `cnt > 0`, push `{cnt, time + n}` to the back of `cooldown` (it finishes cooling at the end of cycle `time + n`, so it's ready for cycle `time + n + 1`).
   - If the front of `cooldown` has `readyTime == time`:
     - Move its `remaining` count back into `ready` and pop it from `cooldown`.
4. Return `time`.

### Key Invariants & Edge Cases
- **Why `readyTime == time` works cleanly:** If `'A'` runs at `t = 1` with `n = 2`, we set `readyTime = 1 + 2 = 3`. At the *end* of tick `t = 3`, `'A'` moves back into `ready`, so it is available to run at `t = 4` (leaving ticks `2` and `3` = 2 gap cycles!).
- **Cooldown `n = 0`:** `readyTime = time + 0 = time`, so the task immediately re-enters `ready` at the end of the same tick -> zero idle time!
- **Idle cycles:** When `ready` is empty but `cooldown` is non-empty, `time++` naturally simulates an idle cycle until the front task wakes up.

---

## 3. Detailed Step-by-Step Trace

Input: `tasks = [A, A, A, B, B, B]`, `n = 2` -> initial `ready = [3, 3]`

| `time` | Pop from `ready` | Push to `cooldown` | Wakes Up (`readyTime == time`)? | `ready` After Tick | `cooldown` After Tick |
| :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | `3` -> `2` | `(2, ready=3)` | No | `[3]` | `[(2, 3)]` |
| 2 | `3` -> `2` | `(2, ready=4)` | No | `[]` | `[(2, 3), (2, 4)]` |
| 3 | *(idle)* | — | Yes: `(2, 3)` | `[2]` | `[(2, 4)]` |
| 4 | `2` -> `1` | `(1, ready=6)` | Yes: `(2, 4)` | `[2]` | `[(1, 6)]` |
| 5 | `2` -> `1` | `(1, ready=7)` | No | `[]` | `[(1, 6), (1, 7)]` |
| 6 | *(idle)* | — | Yes: `(1, 6)` | `[1]` | `[(1, 7)]` |
| 7 | `1` -> `0` (done) | — | Yes: `(1, 7)` | `[1]` | `[]` |
| 8 | `1` -> `0` (done) | — | No | `[]` | `[]` |

Both `ready` and `cooldown` are empty -> return **`8`**.

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(T \log 26) = O(T)$, where $T$ is the total number of intervals (answer). Because there are at most 26 distinct letters, every heap operation takes $O(\log 26) = O(1)$.
- **Space Complexity:** $O(1)$ — at most 26 entries exist across `ready` and `cooldown` combined.

---

## 5. Pattern Transfer (Related LeetCode Problems)

- **LC #767 — Reorganize String** (special case of this exact pattern with cooldown `n = 1`!)
- **LC #358 — Rearrange String k Distance Apart** (exact generalization: Max-Heap + cooldown queue of size `k - 1`)

---

## 6. Implementations

- **Standard C++:** [04-task-scheduler.cpp](04-task-scheduler.cpp) — custom `MaxHeap` + `vector<CooldownEntry>` with a `head` index pointer.
- **Pure Raw-Array C++:** [04-task-scheduler-array.cpp](04-task-scheduler-array.cpp) — zero STL containers; replaces the queue with a fixed-size circular buffer `CooldownEntry cooldown[MAX]`.
