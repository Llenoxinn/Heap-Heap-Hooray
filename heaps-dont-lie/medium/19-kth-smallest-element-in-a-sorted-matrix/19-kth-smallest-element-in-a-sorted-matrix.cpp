#include <iostream>
#include <vector>
using namespace std;

struct Cell {
    int val;
    int r;
    int c;
};

class MinHeap {
private:
    vector<Cell> items;
    int size;

    void heapifyUp(int curr) {
        Cell x = items[curr];
        while (curr / 2 > 0 && x.val < items[curr / 2].val) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        Cell x = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && items[child + 1].val < items[child].val) {
                child++;
            }
            if (items[child].val < x.val) {
                items[curr] = items[child];
                curr = child;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MinHeap() {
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
        if (size == 0) {
            return {0, -1, -1};
        }
        Cell topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) {
            minHeapify(1);
        }
        return topVal;
    }
};

// Approach 1: 2D K-Way Merge MinHeap — O(k log min(n, k)) time, O(min(n, k)) space
int kthSmallestHeap(vector<vector<int>> mat, int k) {
    int n = (int)mat.size();
    MinHeap heap;
    int limit = n < k ? n : k;

    for (int r = 0; r < limit; r++) {
        heap.insert({mat[r][0], r, 0});
    }

    for (int step = 0; step < k - 1; step++) {
        Cell top = heap.extractMin();
        if (top.c + 1 < n) {
            heap.insert({mat[top.r][top.c + 1], top.r, top.c + 1});
        }
    }

    return heap.extractMin().val;
}

int countLessEqual(vector<vector<int>> mat, int n, long long target) {
    int r = n - 1;
    int c = 0;
    int count = 0;
    while (r >= 0 && c < n) {
        if ((long long)mat[r][c] <= target) {
            count += (r + 1);
            c++;
        } else {
            r--;
        }
    }
    return count;
}

// Approach 2: Value-Space Binary Search + Bottom-Left Staircase — O(n log(max - min)) time, O(1) space
int kthSmallestBinarySearch(vector<vector<int>> mat, int k) {
    int n = (int)mat.size();
    long long lo = mat[0][0];
    long long hi = mat[n - 1][n - 1];

    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (countLessEqual(mat, n, mid) < k) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }

    return (int)lo;
}

int runTest(string label, vector<vector<int>> mat, int k, int expected) {
    int ansHeap = kthSmallestHeap(mat, k);
    int ansBS = kthSmallestBinarySearch(mat, k);

    cout << label << " -> Heap: " << ansHeap << ", BinarySearch: " << ansBS
         << " (Expected: " << expected << ")\n";

    if (ansHeap != expected || ansBS != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;

    failures += runTest("Test 1 (LC Example 1)",
                        {{1, 5, 9},
                         {10, 11, 13},
                         {12, 13, 15}},
                        8, 13);

    failures += runTest("Test 2 (LC Example 2 - Single Negative)",
                        {{-5}},
                        1, -5);

    failures += runTest("Test 3 (All Negatives)",
                        {{-10, -5},
                         {-8, -1}},
                        3, -5);

    failures += runTest("Test 4 (Heavy Duplicates)",
                        {{1, 2, 2},
                         {2, 2, 3},
                         {2, 3, 4}},
                        5, 2);

    return failures == 0 ? 0 : 1;
}
