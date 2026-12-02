# 16. Trapping Rain Water II (LC #407)

- **LeetCode Problem:** LC #407
- **Difficulty:** Hard
- **Pattern:** Boundary Min-Heap Flood-Fill (Multi-Source Dijkstra on Max-Path-Height)
- **Reference:** [LeetCode 407 — Trapping Rain Water II](https://leetcode.com/problems/trapping-rain-water-ii/)

---

## Problem Statement

Given an `m x n` integer matrix `heightMap` representing the height of each unit cell in a 2D elevation map, return the **volume of water it can trap after raining**.

### Examples

- **Example 1:**
  ```text
  heightMap = [
    [1, 4, 3, 1, 3, 2],
    [3, 2, 1, 3, 2, 4],
    [2, 3, 3, 2, 3, 1]
  ]
  ```
  Output: `4` (water pools up to level `4` or `3` at interior pockets: `1 + 2 + 1 = 4`)

- **Example 2:**
  ```text
  heightMap = [
    [3, 3, 3, 3, 3],
    [3, 2, 2, 2, 3],
    [3, 2, 1, 2, 3],
    [3, 2, 2, 2, 3],
    [3, 3, 3, 3, 3]
  ]
  ```
  Output: `10`

---

## Step-by-Step Thinking Process

### 1. Spot the Trigger
- Phrases: *"2D elevation map"*, *"volume of water trapped"*.
- In 1D Trapping Rain Water, water at index `i` is bounded by `min(leftMax, rightMax)`.
- In 2D, water can spill out through **any winding 4-directional path** to the outer perimeter! Therefore, water over cell `(r, c)` cannot exceed the **minimum possible maximum-bar-height** along any path from `(r, c)` to the boundary.
- Always expanding inward from the **lowest current boundary wall** guarantees that no lower escape route exists—a direct **Min-Heap Boundary Flood-Fill** (essentially Dijkstra where path cost is `max` edge height instead of `sum`).

### 2. Brute Force Bottleneck
- Running BFS/DFS per interior cell to discover its escape threshold takes $O((m n)^2)$ time.
- Iterative grid relaxation (sweeping all interior cells repeatedly setting `water = max(h, min(4 neighbors))` until convergence) also takes $O((m n)^2)$ worst-case time along snaking valleys.

### 3. Data Structure Design
- **Custom `CellMinHeap` storing `Cell{int h; int r; int c;}`:**
  - `h` represents the **effective enclosing wall height** at `(r, c)` (i.e., `max(grid[r][c], enclosingBoundaryHeight)`).
  - Keeping the lowest enclosing wall at `items[1]` lets us flood its unvisited neighbors safely in a single pass.
- **`visited[m][n]` Boolean Matrix:** Ensures every cell enters the Min-Heap at most once.

### 4. Algorithm Blueprint

#### Approach A: Min-Heap Boundary Flood-Fill (Fastest Optimal)
1. If `m < 3 || n < 3`, return `0` (all cells are on the perimeter, so water spills off immediately).
2. Seed `CellMinHeap` with every perimeter cell `(r, c)`, setting `visited[r][c] = true` (avoiding corner duplicates).
3. Initialize `long long water = 0`.
4. While `!heap.isEmpty()`:
   - Pop lowest boundary cell `u = heap.extractMin()`.
   - For each of its 4 neighbors `(nr, nc)`:
     - If in bounds and `!visited[nr][nc]`:
       - Mark `visited[nr][nc] = true`.
       - If `u.h > heightMap[nr][nc]`, add `u.h - heightMap[nr][nc]` to `water`.
       - Push `{max(u.h, heightMap[nr][nc]), nr, nc}` into `heap`.
5. Return `water`.

#### Approach B: Iterative Relaxation Fixed-Point (Comparison Baseline)
1. Set `water[r][c] = heightMap[r][c]` on the border, and `maxH` (global maximum bar height) in the interior.
2. Repeat until an entire grid sweep makes zero changes:
   - Update every interior cell `water[r][c] = max(heightMap[r][c], min(4 neighbors))`.
3. Sum `water[r][c] - heightMap[r][c]` over all interior cells.

---

## Heaps & Priority Queues vs. Fastest Optimal Solution

| Dimension | `MinHeap` Boundary Flood-Fill — **Fastest Optimal** | Iterative Grid Relaxation |
| :--- | :--- | :--- |
| **Time Complexity** | **$O(m n \log(m n))$** (every cell visited once) | $O((m n)^2)$ worst-case on winding spirals |
| **Space Complexity** | $O(m n)$ (`visited` + heap) | $O(m n)$ (`water` matrix) |
| **Why Best** | Guaranteed single visit per cell regardless of terrain shape | Simple grid loops, but quadratic worst case |
| **Key Trade-Off** | Slight $\log(mn)$ heap overhead guarantees worst-case efficiency | Fast only on shallow/convex basins |

---

## Step-by-Step Dry-Run Trace

Input: `3x6` grid from Example 1:
```text
[1, 4, 3, 1, 3, 2]
[3, 2, 1, 3, 2, 4]
[2, 3, 3, 2, 3, 1]
```

Interior cells are `(1,1)=2`, `(1,2)=1`, `(1,3)=3`, `(1,4)=2`.
The lowest perimeter wall adjacent to interior cells is height `3` (e.g., `(1,0)=3`, `(0,2)=3`, `(2,1)=3`, `(2,2)=3`, `(0,4)=3`, `(2,4)=3`), EXCEPT `(0,3)=1`? No! Look closely: `(0,3)=1` borders `(1,3)=3` (`1 < 3`, traps `0` at `(1,3)`), while `(0,1)=4, (0,2)=3, (1,0)=3, (2,1)=3, (2,2)=3, (1,3)=3` surround `(1,1)=2` and `(1,2)=1`!

| Popped Lowest Wall `(h, r, c)` | Unvisited Interior Neighbor | Grid Height | Trapped Water | Pushed Wall Height |
| :--- | :---: | :---: | :---: | :---: |
| `(1, 0, 3)` (height `1`) | `(1, 3)` | `3` | `0` | `(3, 1, 3)` |
| `(2, 2, 3)` (height `2`) | *(none new)* | — | — | — |
| `(3, 1, 0)` (height `3`) | `(1, 1)` | `2` | `3 - 2 = +1` | `(3, 1, 1)` |
| `(3, 1, 1)` (height `3`) | `(1, 2)` | `1` | `3 - 1 = +2` | `(3, 1, 2)` |
| `(3, 0, 4)` (height `3`) | `(1, 4)` | `2` | `3 - 2 = +1` | `(3, 1, 4)` |

Total trapped water: `1 + 2 + 1 =` **`4`**.

---

## Edge Cases & Common Pitfalls

- **Grid thinner than 3 rows or 3 columns (`m <= 2 || n <= 2`):** Every cell sits on the outer edge -> water always escapes -> immediately return `0`.
- **Double-pushing corners:** Mark `visited[r][c] = true` inside an `if (!visited[r][c])` guard when seeding top/bottom rows and left/right columns so corners are pushed once.
- **Volume overflow:** For a `200 x 200` grid with heights up to `20000`, `water` reaches $8 \times 10^8$, safely stored in `long long`.
- **No global arrays:** Keep direction offsets `dr[4]` and `dc[4]` strictly inside the function scope.

---

## Implementations & Comparison

- **Standard C++:** [16-trapping-rain-water-ii.cpp](16-trapping-rain-water-ii.cpp) — Boundary `CellMinHeap` ($O(mn \log(mn))$) vs. Iterative Relaxation baseline.
- **Pure Raw-Array C++:** [16-trapping-rain-water-ii-array.cpp](16-trapping-rain-water-ii-array.cpp) — 2D fixed raw grids `int grid[MAXR][MAXC]`, zero STL containers.

---

## Time & Space Complexity

- **Boundary Min-Heap Flood-Fill (Optimal):** $O(m n \log(m n))$ time, $O(m n)$ space.
- **Iterative Relaxation Baseline:** $O((m n)^2)$ worst-case time, $O(m n)$ space.
