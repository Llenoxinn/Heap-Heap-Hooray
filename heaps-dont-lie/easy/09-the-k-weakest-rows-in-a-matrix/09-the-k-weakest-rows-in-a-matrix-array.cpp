#include <iostream>
#define MAXR 105
#define MAXC 105
using namespace std;

struct RowInfo {
    int soldiers;
    int idx;
};

bool isStronger(RowInfo a, RowInfo b) {
    if (a.soldiers != b.soldiers) {
        return a.soldiers > b.soldiers;
    }
    return a.idx > b.idx;
}

class MaxHeap {
private:
    RowInfo items[MAXR];
    int size;

    void heapifyUp(int curr) {
        RowInfo r = items[curr];
        while (curr / 2 > 0 && isStronger(r, items[curr / 2])) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = r;
    }

    void maxHeapify(int curr) {
        RowInfo r = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && isStronger(items[child + 1], items[child])) {
                child++;
            }
            if (isStronger(items[child], r)) {
                items[curr] = items[child];
                curr = child;
            } else {
                break;
            }
        }
        items[curr] = r;
    }

public:
    MaxHeap() {
        size = 0;
    }

    bool insert(RowInfo r) {
        if (size >= MAXR - 1) {
            return false;
        }
        items[++size] = r;
        heapifyUp(size);
        return true;
    }

    RowInfo extractMax() {
        if (size == 0) {
            RowInfo empty = {0, -1};
            return empty;
        }
        RowInfo topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) {
            maxHeapify(1);
        }
        return topVal;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return size == 0;
    }
};

int countSoldiers(int row[], int cols) {
    int lo = 0;
    int hi = cols - 1;
    int firstZero = cols;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (row[mid] == 0) {
            firstZero = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return firstZero;
}

// Approach 1: Binary Search + Bounded Max-Heap — O(m log n + m log k) time, O(k) space
int kWeakestRowsHeap(int mat[MAXR][MAXC], int m, int n, int k, int out[]) {
    if (k <= 0 || m <= 0 || n <= 0) return 0;

    MaxHeap maxHeap;
    for (int r = 0; r < m; r++) {
        RowInfo info = {countSoldiers(mat[r], n), r};
        maxHeap.insert(info);
        if (maxHeap.getSize() > k) {
            maxHeap.extractMax();
        }
    }

    int count = 0;
    while (!maxHeap.isEmpty()) {
        out[count++] = maxHeap.extractMax().idx;
    }
    int left = 0;
    int right = count - 1;
    while (left < right) {
        int tmp = out[left];
        out[left] = out[right];
        out[right] = tmp;
        left++;
        right--;
    }
    return count;
}

// Approach 2: Column-First Vertical Sweep — O(m * n) worst-case time, O(1) space
int kWeakestRowsVertical(int mat[MAXR][MAXC], int m, int n, int k, int out[]) {
    if (k <= 0 || m <= 0 || n <= 0) return 0;

    int count = 0;
    for (int c = 0; c < n; c++) {
        for (int r = 0; r < m; r++) {
            if (mat[r][c] == 0 && (c == 0 || mat[r][c - 1] == 1)) {
                out[count++] = r;
                if (count == k) {
                    return count;
                }
            }
        }
    }

    for (int r = 0; r < m; r++) {
        if (mat[r][n - 1] == 1) {
            out[count++] = r;
            if (count == k) {
                return count;
            }
        }
    }

    return count;
}

void printArr(int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << arr[i];
    }
    cout << "]";
}

int verifyCase(int mat[MAXR][MAXC], int m, int n, int k, int expected[]) {
    int outHeap[MAXR];
    int outVert[MAXR];
    int lenH = kWeakestRowsHeap(mat, m, n, k, outHeap);
    int lenV = kWeakestRowsVertical(mat, m, n, k, outVert);

    cout << " -> Heap: ";
    printArr(outHeap, lenH);
    cout << ", Vertical: ";
    printArr(outVert, lenV);
    cout << "\n";

    if (lenH != k || lenV != k) return 1;
    for (int i = 0; i < k; i++) {
        if (outHeap[i] != expected[i] || outVert[i] != expected[i]) {
            return 1;
        }
    }
    return 0;
}

int main() {
    int failures = 0;

    int m1[MAXR][MAXC] = {
        {1, 1, 0, 0, 0},
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {1, 1, 1, 1, 1}
    };
    int e1[] = {2, 0, 3};
    cout << "Test 1 (LC Example 1)";
    failures += verifyCase(m1, 5, 5, 3, e1);

    int m2[MAXR][MAXC] = {
        {1, 0, 0, 0},
        {1, 1, 1, 1},
        {1, 0, 0, 0},
        {1, 0, 0, 0}
    };
    int e2[] = {0, 2};
    cout << "Test 2 (LC Example 2)";
    failures += verifyCase(m2, 4, 4, 2, e2);

    int m3[MAXR][MAXC] = {
        {1, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    };
    int e3[] = {0, 1};
    cout << "Test 3 (All-Ones Rows)";
    failures += verifyCase(m3, 3, 3, 2, e3);

    int m4[MAXR][MAXC] = {
        {0, 0, 0},
        {1, 0, 0},
        {0, 0, 0}
    };
    int e4[] = {0, 2, 1};
    cout << "Test 4 (All-Zeros Rows)";
    failures += verifyCase(m4, 3, 3, 3, e4);

    return failures == 0 ? 0 : 1;
}
