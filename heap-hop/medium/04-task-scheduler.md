# 04. Task Scheduler (LeetCode #621)

- **Difficulty:** Medium
- **Reference:** [LeetCode 621 — Task Scheduler](https://leetcode.com/problems/task-scheduler/)

---

## Problem Statement

Given a list of CPU `tasks` (`'A'`–`'Z'`) and a non-negative cooldown interval `n`, identical tasks must be separated by at least `n` intervals. Each interval executes one task or stays idle. Return the minimum number of intervals needed to finish all tasks.

---

## Pattern Recognition & Intuition

- **Greedy Choice:** Always schedule the available task with the **highest remaining frequency** so bottleneck tasks finish as early as possible.
- **Max-Heap + Cooldown Queue:**
  1. Push all positive task counts into a **Max-Heap**.
  2. At each tick `time++`, pop the largest available count `cnt`, decrement it, and if `cnt - 1 > 0`, push `(cnt - 1, time + n)` into a FIFO **cooldown queue**.
  3. Whenever the front of the cooldown queue has `readyTime == time`, move its count back into the Max-Heap.

---

## Step-by-Step Trace (`tasks = [A, A, A, B, B, B]`, `n = 2`)

1. `t=1`: run `A` (`2` left, ready at `3`).
2. `t=2`: run `B` (`2` left, ready at `4`).
3. `t=3`: idle; `A(2)` wakes up at `t=3`.
4. `t=4`: run `A` (`1` left, ready at `6`); `B(2)` wakes up at `t=4`.
5. `t=5`: run `B` (`1` left, ready at `7`).
6. `t=6`: idle; `A(1)` wakes up at `t=6`.
7. `t=7`: run `A` (done); `B(1)` wakes up at `t=7`.
8. `t=8`: run `B` (done) -> Total = `8`.

---

## Time & Space Complexity

- **Time Complexity:** $O(T \log 26) = O(T)$ where $T$ is total intervals (bounded by $26$ distinct task types).
- **Space Complexity:** $O(1)$ (at most 26 entries in the heap and cooldown queue).

---

## Implementations

- **Standard C++:** [04-task-scheduler.cpp](04-task-scheduler.cpp)
- **Pure Raw-Array C++:** [04-task-scheduler-array.cpp](04-task-scheduler-array.cpp)
