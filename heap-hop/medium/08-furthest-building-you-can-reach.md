# 08. Furthest Building You Can Reach (LeetCode #1642)

- **Difficulty:** Medium
- **Pattern:** Regret / Swap Greedy with a Min-Heap
- **Reference:** [LeetCode 1642 — Furthest Building You Can Reach](https://leetcode.com/problems/furthest-building-you-can-reach/)

---

## 1. Problem Statement

You start at building `0` and move to building `1, 2, ...` with `bricks` bricks and `ladders` ladders:
- If `heights[i + 1] <= heights[i]`, you jump down or across **for free**.
- If `heights[i + 1] > heights[i]`, you must climb `diff = heights[i + 1] - heights[i]` using either **`diff` bricks** OR **1 ladder** (a ladder can climb *any* height!).

Return the **furthest building index** (0-indexed) you can reach.

---

## 2. How to Approach This Problem (Mental Model)

### Why Simple Greedy Fails
You might think: *"Use bricks first, save ladders for later"* — **WRONG!** What if you burn all your bricks on an early climb of `100`, leaving you unable to climb two small jumps of `2` and `3` later?
What about *"Use ladders first, then bricks"*? — **ALSO WRONG** on its own, because you might waste a precious ladder on a tiny climb of `1` and then hit a massive climb of `100`!

### The "Aha!" Moment (Greedy With Regret / Time-Travel Swap!)
Look at the optimal strategy if you could see the future:
- **Ladders** are worth the most on the **`ladders` LARGEST climbs**.
- **Bricks** should pay for all the **smaller climbs**.

How do we achieve that *without* seeing the future? **Use ladders optimistically, and swap later!**
1. Every time you encounter a positive climb `diff`, **tentatively assign it a ladder** by pushing `diff` into a **Min-Heap**.
2. As long as `ladderHeap.size <= ladders`, you haven't even spent a single brick yet!
3. The moment `ladderHeap.size > ladders`, you've used 1 too many ladders — so **take back the ladder from the SMALLEST climb** (`ladderHeap.extractMin()`) and pay for that smallest climb with `bricks` instead!
4. If `bricks < 0`, you can't even pay for the smallest climbs with bricks, so you're stuck at building `i`!

### Min-Heap vs. Max-Heap Decision Rule
- We store ladder-assigned climbs and need to **swap out the SMALLEST climb** to pay with bricks -> **Min-Heap** of size `ladders`.
- *(Mirror approach: you can also spend bricks first and push climbs into a Max-Heap, swapping the largest brick climb for a ladder when `bricks < 0`. Both are $O(n \log n)$, and the Min-Heap version keeps heap size bounded by `ladders`!)*

### Step-by-Step Algorithm (Plain English)
1. Create an empty `MinHeap` called `ladderClimbs`.
2. For `i = 0` to `n - 2`:
   - `diff = heights[i + 1] - heights[i]`.
   - If `diff <= 0`, `continue` (free move).
   - `ladderClimbs.insert(diff)`.
   - If `ladderClimbs.getSize() > ladders`:
     - `bricks -= ladderClimbs.extractMin()`.
   - If `bricks < 0`, return `i`.
3. If the loop finishes, you reached the last building -> return `n - 1`.

### Key Invariants & Edge Cases
- **Invariant:** At step `i`, `ladderClimbs` holds the `min(positiveClimbs, ladders)` **largest** climbs seen so far, and `bricks` has paid for every other climb.
- **`ladders == 0`:** Every positive climb immediately triggers `size (1) > 0`, gets popped, and is paid with `bricks`. Works with zero special cases!
- **Can reach the end:** Returns `n - 1`.

---

## 3. Detailed Step-by-Step Trace

Input: `heights = [4, 2, 7, 6, 9, 14, 12]`, `bricks = 5`, `ladders = 1`

| Move `i -> i+1` | `diff` | Action on `ladderClimbs` (Min-Heap) | `size > 1`? | Bricks Left | Status |
| :---: | :---: | :--- | :---: | :---: | :--- |
| `0 -> 1` (`4 -> 2`) | `-2` | Free | No | `5` | Continue |
| `1 -> 2` (`2 -> 7`) | `+5` | Insert `5` -> `[5]` | No (`1 <= 1`) | `5` | Continue |
| `2 -> 3` (`7 -> 6`) | `-1` | Free | No | `5` | Continue |
| `3 -> 4` (`6 -> 9`) | `+3` | Insert `3` -> `[3, 5]` | Yes: pop `3` | `5 - 3 = 2` | Continue |
| `4 -> 5` (`9 -> 14`) | `+5` | Insert `5` -> `[5, 5]` | Yes: pop `5` | `2 - 5 = -3` | **Stop -> return `4`** |

We reached building **`4`** (using 3 bricks for `6 -> 9` and 1 ladder for `2 -> 7`).

---

## 4. Time & Space Complexity

- **Time Complexity:** $O(n \log L)$ where $L = \text{ladders}$ (heap size never exceeds `L + 1`).
- **Space Complexity:** $O(L)$ for the Min-Heap.

---

## 5. Pattern Transfer (Related LeetCode Problems)

This **"commit greedily, then undo your worst decision using a heap"** pattern (called *Regret Greedy*) is a secret weapon for Medium/Hard problems:
- **LC #630 — Course Schedule III** (take courses greedily; if past deadline, drop the *longest* course using a Max-Heap)
- **LC #871 — Minimum Number of Refueling Stops** (drive past gas stations pushing fuel into a Max-Heap; when tank hits 0, retroactively refuel at the biggest passed station!)

---

## 6. Implementations

- **Standard C++:** [08-furthest-building-you-can-reach.cpp](08-furthest-building-you-can-reach.cpp) — custom `MinHeap` backed by `std::vector`.
- **Pure Raw-Array C++:** [08-furthest-building-you-can-reach-array.cpp](08-furthest-building-you-can-reach-array.cpp) — zero STL containers; uses `int items[MAX]` and raw `int heights[], int n`.
