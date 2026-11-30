# Part 2 — 04. ER Hospital Triage Queue (Priority Scheduling Story Problem)

- **Exam Part:** Part 2 — Application (Story-Based Priority Queue ADT Modeling)
- **Allowed Operations ONLY:** `insert(Patient)`, `extractMin()`, `getMin()`, `isEmpty()`, `getSize()`

---

## 1. Problem Statement

An Emergency Room receives patients over time. Each patient has:
- `patientId` (integer ID)
- `severity` (`1` = Critical, `2` = Urgent, `3` = Moderate, `4` = Minor — **smaller number = higher priority**)
- `arrivalOrder` (increasing arrival timestamp `1, 2, 3, ...`)

When a doctor is free, they always treat the patient with the **most severe condition** (smallest `severity`). If two patients have the **same `severity`**, the one who **arrived earlier** (smaller `arrivalOrder`) is treated first (FIFO tie-breaking!).

Given a sequence of events (`ARRIVE` or `TREAT`), simulate the ER using ONLY the `MinHeap` ADT and output the order in which patients are treated.

---

## 2. How to Approach This Problem (Exam Mental Model)

### Why a Normal Queue Fails & Why a Heap Alone Needs a Tie-Breaker
- A normal FIFO `Queue` ignores `severity` (a minor scratch arriving first would block a heart attack!).
- A raw `MinHeap` keyed *only* by `severity` is **NOT stable** — heaps can swap equal-priority elements during percolation, breaking FIFO order among patients with equal severity!
- **Exam Solution:** Define priority comparison on **`(severity, arrivalOrder)`**:
  - `a` comes before `b` if `a.severity < b.severity`, OR (`a.severity == b.severity` AND `a.arrivalOrder < b.arrivalOrder`).
  - Now the `MinHeap` ADT guarantees BOTH **highest severity first** AND **FIFO fairness on ties**!

---

## 3. Detailed Step-by-Step Trace

Events:
1. `ARRIVE(id=101, sev=3)` -> `arrival=1` -> heap: `{(3, 1, #101)}`
2. `ARRIVE(id=102, sev=1)` -> `arrival=2` -> heap: `{(1, 2, #102), (3, 1, #101)}`
3. `ARRIVE(id=103, sev=1)` -> `arrival=3` -> heap: `{(1, 2, #102), (3, 1, #101), (1, 3, #103)}`
4. `TREAT` -> pops **`#102`** (`sev=1, arr=2` beats `#103` `sev=1, arr=3`!)
5. `ARRIVE(id=104, sev=2)` -> `arrival=4`
6. `TREAT` -> pops **`#103`** (`sev=1`)
7. `TREAT` -> pops **`#104`** (`sev=2`)
8. `TREAT` -> pops **`#101`** (`sev=3`)

Treatment order: **`102 -> 103 -> 104 -> 101`**.

---

## 4. Time & Space Complexity (Exam Answer Format)

- **Each `ARRIVE` (`insert`):** **$O(\log n)$** where `n` is the number of currently waiting patients.
- **Each `TREAT` (`extractMin`):** **$O(\log n)$**.
- **For `m` total events:** **$O(m \log n)$** time and **$O(n)$** space.

---

## 5. Implementation

- **Pure ADT C++:** [04-er-triage-adt.cpp](04-er-triage-adt.cpp)
