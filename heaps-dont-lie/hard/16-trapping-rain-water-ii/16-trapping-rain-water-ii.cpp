#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Cell {
    int h;
    int r;
    int c;
};

class CellMinHeap {
private:
    vector<Cell> items;
    int size;

    void heapifyUp(int curr) {
        Cell x = items[curr];
        while (curr / 2 > 0 && x.h < items[curr / 2].h) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        Cell x = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && items[child + 1].h < items[child].h) {
                child++;
            }
            if (items[child].h < x.h) {
                items[curr] = items[child];
                curr = child;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    CellMinHeap() {
        items.push_back({0, -1, -1}); // 1-indexed sentinel
        size = 0;
    }

    void insert(Cell x) {
        size++;
        if (size < (int)items.size()) {
            items[size] = x;
        } else {
            items.push_back(x);
        }
        heapifyUp(size);
    }

    Cell extractMin() {
        if (size == 0) return {0, -1, -1};
        Cell topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return topVal;
    }

    bool isEmpty() {
        return size == 0;
    }
};

// Approach 1 (Fastest Optimal): Min-Heap Boundary Flood-Fill — O(mn log(mn)) time, O(mn) space
long long trapRainWaterHeap(vector<vector<int>> grid) {
    int m = (int)grid.size();
    if (m < 3) return 0;
    int n = (int)grid[0].size();
    if (n < 3) return 0;

    vector<vector<bool>> visited(m, vector<bool>(n, false));
    CellMinHeap heap;

    for (int r = 0; r < m; r++) {
        if (!visited[r][0]) {
            visited[r][0] = true;
            heap.insert({grid[r][0], r, 0});
        }
        if (!visited[r][n - 1]) {
            visited[r][n - 1] = true;
            heap.insert({grid[r][n - 1], r, n - 1});
        }
    }
    for (int c = 0; c < n; c++) {
        if (!visited[0][c]) {
            visited[0][c] = true;
            heap.insert({grid[0][c], 0, c});
        }
        if (!visited[m - 1][c]) {
            visited[m - 1][c] = true;
            heap.insert({grid[m - 1][c], m - 1, c});
        }
    }

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    long long water = 0;

    while (!heap.isEmpty()) {
        Cell u = heap.extractMin();
        for (int d = 0; d < 4; d++) {
            int nr = u.r + dr[d];
            int nc = u.c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && !visited[nr][nc]) {
                visited[nr][nc] = true;
                if (u.h > grid[nr][nc]) {
                    water += (long long)(u.h - grid[nr][nc]);
                }
                int nextH = u.h > grid[nr][nc] ? u.h : grid[nr][nc];
                heap.insert({nextH, nr, nc});
            }
        }
    }

    return water;
}

// Approach 2 (Baseline): Iterative Grid Relaxation — O((mn)^2) worst-case time, O(mn) space
long long trapRainWaterRelax(vector<vector<int>> grid) {
    int m = (int)grid.size();
    if (m < 3) return 0;
    int n = (int)grid[0].size();
    if (n < 3) return 0;

    int maxH = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] > maxH) maxH = grid[r][c];
        }
    }

    vector<vector<int>> level(m, vector<int>(n, maxH));
    for (int r = 0; r < m; r++) {
        level[r][0] = grid[r][0];
        level[r][n - 1] = grid[r][n - 1];
    }
    for (int c = 0; c < n; c++) {
        level[0][c] = grid[0][c];
        level[m - 1][c] = grid[m - 1][c];
    }

    bool changed = true;
    while (changed) {
        changed = false;
        for (int r = 1; r < m - 1; r++) {
            for (int c = 1; c < n - 1; c++) {
                int minNb = level[r - 1][c];
                if (level[r + 1][c] < minNb) minNb = level[r + 1][c];
                if (level[r][c - 1] < minNb) minNb = level[r][c - 1];
                if (level[r][c + 1] < minNb) minNb = level[r][c + 1];

                int nextLevel = grid[r][c] > minNb ? grid[r][c] : minNb;
                if (nextLevel < level[r][c]) {
                    level[r][c] = nextLevel;
                    changed = true;
                }
            }
        }
    }

    long long water = 0;
    for (int r = 1; r < m - 1; r++) {
        for (int c = 1; c < n - 1; c++) {
            water += (long long)(level[r][c] - grid[r][c]);
        }
    }
    return water;
}

int runTest(string label, vector<vector<int>> grid, long long expected) {
    long long ansHeap = trapRainWaterHeap(grid);
    long long ansRelax = trapRainWaterRelax(grid);

    cout << label << " -> MinHeap: " << ansHeap << ", Relax: " << ansRelax
         << " (Expected: " << expected << ")\n";

    if (ansHeap != expected || ansRelax != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;

    failures += runTest("Test 1 (LC Example 1 - 3x6 Basin)",
                        {{1, 4, 3, 1, 3, 2},
                         {3, 2, 1, 3, 2, 4},
                         {2, 3, 3, 2, 3, 1}},
                        4);

    failures += runTest("Test 2 (LC Example 2 - Nested Walls)",
                        {{3, 3, 3, 3, 3},
                         {3, 2, 2, 2, 3},
                         {3, 2, 1, 2, 3},
                         {3, 2, 2, 2, 3},
                         {3, 3, 3, 3, 3}},
                        10);

    failures += runTest("Test 3 (Degenerate 2x3)",
                        {{5, 1, 5},
                         {5, 1, 5}},
                        0);

    failures += runTest("Test 4 (Single 3x3 Pit)",
                        {{9, 7, 9},
                         {8, 2, 6},
                         {9, 8, 9}},
                        4);

    return failures == 0 ? 0 : 1;
}
