#include <iostream>
#define MAXN 64
using namespace std;

struct Cell {
    int val;
    int r;
    int c;
};

class MinHeap {
private:
    Cell items[MAXN + 2];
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
        size = 0;
    }

    bool insert(Cell x) {
        if (size >= MAXN) {
            return false;
        }
        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    Cell extractMin() {
        if (size == 0) {
            Cell empty = {0, -1, -1};
            return empty;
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

// Approach 1: Raw-Array 2D K-Way Merge MinHeap — O(k log min(n, k)) time, O(min(n, k)) space
int kthSmallestHeap(int mat[MAXN][MAXN], int n, int k) {
    MinHeap heap;
    int limit = n < k ? n : k;
    for (int r = 0; r < limit; r++) {
        Cell c = {mat[r][0], r, 0};
        heap.insert(c);
    }

    for (int step = 0; step < k - 1; step++) {
        Cell top = heap.extractMin();
        if (top.c + 1 < n) {
            Cell next = {mat[top.r][top.c + 1], top.r, top.c + 1};
            heap.insert(next);
        }
    }

    return heap.extractMin().val;
}

int countLessEqual(int mat[MAXN][MAXN], int n, long long target) {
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

// Approach 2: Value-Space Binary Search + Staircase — O(n log(max - min)) time, O(1) space
int kthSmallestBinarySearch(int mat[MAXN][MAXN], int n, int k) {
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

int verifyCase(int mat[MAXN][MAXN], int n, int k, int expected) {
    int ansHeap = kthSmallestHeap(mat, n, k);
    int ansBS = kthSmallestBinarySearch(mat, n, k);
    cout << "Heap: " << ansHeap << ", BinarySearch: " << ansBS
         << " (Expected: " << expected << ")\n";
    return (ansHeap == expected && ansBS == expected) ? 0 : 1;
}

int main() {
    int failures = 0;

    int m1[MAXN][MAXN] = {
        {1, 5, 9},
        {10, 11, 13},
        {12, 13, 15}
    };
    cout << "Test 1 (LC Example 1) -> ";
    failures += verifyCase(m1, 3, 8, 13);

    int m2[MAXN][MAXN] = {
        {-5}
    };
    cout << "Test 2 (LC Example 2 - Single Negative) -> ";
    failures += verifyCase(m2, 1, 1, -5);

    int m3[MAXN][MAXN] = {
        {-10, -5},
        {-8, -1}
    };
    cout << "Test 3 (All Negatives) -> ";
    failures += verifyCase(m3, 2, 3, -5);

    int m4[MAXN][MAXN] = {
        {1, 2, 2},
        {2, 2, 3},
        {2, 3, 4}
    };
    cout << "Test 4 (Heavy Duplicates) -> ";
    failures += verifyCase(m4, 3, 5, 2);

    return failures == 0 ? 0 : 1;
}
