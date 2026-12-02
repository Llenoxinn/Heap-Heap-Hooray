# 17. Task Scheduler (LC #621)

- **LeetCode Problem:** LC #621
- **Difficulty:** Medium
- **Pattern:** Greedy Max-Heap + Cooldown Queue / Greedy Frame Math
- **Reference:** [LeetCode 621 — Task Scheduler](https://leetcode.com/problems/task-scheduler/)

---

## Problem Statement

You are given an array of CPU `tasks`, each labeled with an uppercase letter `'A'` to `'Z'`, and a non-negative integer `n` representing the **cooldown interval** between two **identical** tasks.

In each CPU interval, the CPU can complete **one task** from `tasks` or remain **idle**. Identical tasks must be separated by at least `n` intervals (so if `'A'` executes at interval `t`, the next `'A'` cannot execute until interval `t + n + 1`).

Return the **minimum number of CPU intervals** required to complete all tasks.

### Examples

- **Example 1:** `tasks = ['A','A','A','B','B','B']`, `n = 2` -> Output: `8`
  - Schedule: `A -> B -> idle -> A -> B -> idle -> A -> B`
- **Example 2:** `tasks = ['A','C','A','B','D','B']`, `n = 1` -> Output: `6`
  - Schedule: `A -> B -> C -> D -> A -> B` (zero idles)
- **Example 3:** `tasks = ['A','A','A','B','B','B']`, `n = 3` -> Output: `10`
  - Schedule: `A -> B -> idle -> idle -> A -> B -> idle -> idle -> A -> B`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrases: *"cooldown `n` between identical tasks"*, *"minimum total intervals"*.
- Running the **most frequent available task** starts its cooldown timer as early as possible and avoids leaving high-frequency tasks marooned at the end.

### 2. Brute Force Bottleneck
- Exploring all schedules via backtracking takes $O(m!)$ time.

### 3. Data Structure Design
- **Frequency Table (`freq[26]`):** Only counts matter once tasks are separated—task letters themselves aren't needed after counting.
- **Custom `MaxHeap` (`ready`):** Stores remaining counts of all tasks not currently cooling down.
- **Custom FIFO `CooldownQueue`:** Because every task has the *same* cooldown `n`, tasks enter cooldown in non-decreasing `readyTime` order, so a simple FIFO queue (not a second heap!) tracks `{remaining, readyTime}`.
- **Greedy Frame Math ($O(m)$ Optimal):**
  - Let `maxFreq` be the highest frequency among all tasks, and `countMax` be how many distinct tasks share `maxFreq`.
  - Place the `maxFreq` occurrences of those `countMax` heaviest tasks as frame pillars separated by `n` slots: `(maxFreq - 1)` frames of width `(n + 1)`, plus a final partial frame of size `countMax`:
    $$\text{frameSlots} = (\text{maxFreq} - 1) \times (n + 1) + \text{countMax}$$
  - Remaining less-frequent tasks either pack into the gaps or expand the frames seamlessly without adding idles, so the exact minimum intervals is:
    $$\max\big(\text{len}(\text{tasks}),\; (\text{maxFreq} - 1)(n + 1) + \text{countMax}\big)$$

### 4. Algorithm Blueprint

#### Approach A: Max-Heap + Cooldown Queue Simulation
1. Count `freq[ch - 'A']` for every character in `tasks`, pushing all non-zero counts into `MaxHeap ready`.
2. Initialize `time = 0` and an empty FIFO `cooldown` queue (`vector` + `head` index, or circular raw array).
3. While `!ready.isEmpty() || !cooldown.isEmpty()`:
   - `time++`.
   - If `!ready.isEmpty()`:
     - Pop `rem = ready.extractMax() - 1`.
     - If `rem > 0`, push `{rem, time + n}` to `cooldown`.
   - If `!cooldown.isEmpty() && cooldown.front().readyTime == time`:
     - Pop front and insert its `rem` back into `ready`.
4. Return `time`.

#### Approach B: Greedy Frame Math Formula (Fastest Optimal)
1. Compute `freq[26]`, `maxFreq`, and `countMax`.
2. If `tasks` is empty, return `0`.
3. Return `max((int)tasks.size(), (maxFreq - 1) * (n + 1) + countMax)`.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | `MaxHeap` + Cooldown Queue | Greedy Frame Math Formula |
| :--- | :--- | :--- |
| **Time Complexity** | $O(T \log 26) = O(T)$ ($T$ = total intervals) | **$O(m)$** ($m = \text{tasks.size()}$) |
| **Space Complexity** | $O(1)$ (at most 26 entries) | **$O(1)$** (fixed `freq[26]`) |
| **Schedule Output** | Reconstructs an exact valid execution sequence | Returns total interval count only |
| **Key Trade-Off** | Handles per-task custom cooldowns or schedule printing | Instant $O(m)$ math even when `n = 10^5` causes huge idle gaps |

---

## Step-by-Step Dry-Run Trace

Input: `tasks = ['A','A','A','B','B','B']`, `n = 2` -> initial `ready = [3, 3]`

| `time` | Pop `ready` | Push `cooldown` | Wakes Up (`readyTime == time`)? | `ready` After | `cooldown` After |
| :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | `3` -> `2` | `(2, 3)` | No | `[3]` | `[(2, 3)]` |
| 2 | `3` -> `2` | `(2, 4)` | No | `[]` | `[(2, 3), (2, 4)]` |
| 3 | *(idle)* | — | `(2, 3)` | `[2]` | `[(2, 4)]` |
| 4 | `2` -> `1` | `(1, 6)` | `(2, 4)` | `[2]` | `[(1, 6)]` |
| 5 | `2` -> `1` | `(1, 7)` | No | `[]` | `[(1, 6), (1, 7)]` |
| 6 | *(idle)* | — | `(1, 6)` | `[1]` | `[(1, 7)]` |
| 7 | `1` -> `0` | — | `(1, 7)` | `[1]` | `[]` |
| 8 | `1` -> `0` | — | No | `[]` | `[]` |

Result: **`8`**.
Formula Check: `maxFreq = 3, countMax = 2` -> `(3 - 1) * (2 + 1) + 2 = 2 * 3 + 2 = 8` -> `max(6, 8) =` **`8`**.

---

## Edge Cases & Common Pitfalls

- **`n = 0`:** Cooldown `time + 0 == time` means a popped task wakes up at the *end* of the same tick so it can execute again on the very next tick (`time + 1`). Do **not** skip the wake-up check when `n == 0`.
- **More distinct tasks than `n + 1`:** Frame slots become smaller than `tasks.size()`, which is why `max(tasks.size(), frameSlots)` is essential.
- **Large `n` with `MaxHeap`:** If `n` were huge ($10^5$), advancing `time` one by one wastes iterations; jumping `time` to `cooldown.front().readyTime - 1` when `ready` is empty is a trivial speedup if needed.

---

## Implementations & Comparison

- **Standard C++:** [17-task-scheduler.cpp](17-task-scheduler.cpp) — `MaxHeap` + `vector`-backed FIFO `CooldownQueue` vs. $O(m)$ Frame Math.
- **Pure Raw-Array C++:** [17-task-scheduler-array.cpp](17-task-scheduler-array.cpp) — circular-buffer `CooldownEntry q[MAX]` + raw `char tasks[]`, zero STL containers.

---

## Time & Space Complexity

- **Max-Heap + Cooldown Queue:** $O(T \log 26) = O(T)$ time where $T$ is total intervals, $O(1)$ space.
- **Greedy Frame Math:** $O(m)$ time where $m$ is `tasks.size()`, $O(1)$ space.
