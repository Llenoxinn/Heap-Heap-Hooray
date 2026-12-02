#include <iostream>
#include <vector>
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
    vector<RowInfo> items;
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
        items.push_back({0, -1}); // 1-indexed sentinel
        size = 0;
    }

    void insert(RowInfo r) {
        size++;
        if (size < (int)items.size()) {
            items[size] = r;
        } else {
            items.push_back(r);
        }
        heapifyUp(size);
    }

    RowInfo extractMax() {
        if (size == 0) {
            return {0, -1};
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

int countSoldiers(vector<int> row) {
    int lo = 0;
    int hi = (int)row.size() - 1;
    int firstZero = (int)row.size();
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

// Approach 1: Binary Search + Bounded Max-Heap of size k — O(m log n + m log k) time, O(k) space
vector<int> kWeakestRowsHeap(vector<vector<int>> mat, int k) {
    vector<int> result;
    if (k <= 0 || mat.empty()) return result;

    MaxHeap maxHeap;
    int m = (int)mat.size();
    for (int r = 0; r < m; r++) {
        int s = countSoldiers(mat[r]);
        maxHeap.insert({s, r});
        if (maxHeap.getSize() > k) {
            maxHeap.extractMax();
        }
    }

    while (!maxHeap.isEmpty()) {
        result.push_back(maxHeap.extractMax().idx);
    }
    int left = 0;
    int right = (int)result.size() - 1;
    while (left < right) {
        int tmp = result[left];
        result[left] = result[right];
        result[right] = tmp;
        left++;
        right--;
    }
    return result;
}

// Approach 2: Column-First Vertical Sweep — O(m * n) worst-case time, O(1) auxiliary space
vector<int> kWeakestRowsVertical(vector<vector<int>> mat, int k) {
    vector<int> result;
    if (k <= 0 || mat.empty() || mat[0].empty()) return result;

    int m = (int)mat.size();
    int n = (int)mat[0].size();

    for (int c = 0; c < n; c++) {
        for (int r = 0; r < m; r++) {
            if (mat[r][c] == 0 && (c == 0 || mat[r][c - 1] == 1)) {
                result.push_back(r);
                if ((int)result.size() == k) {
                    return result;
                }
            }
        }
    }

    for (int r = 0; r < m; r++) {
        if (mat[r][n - 1] == 1) {
            result.push_back(r);
            if ((int)result.size() == k) {
                return result;
            }
        }
    }

    return result;
}

void printVec(vector<int> v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

int runTest(string label, vector<vector<int>> mat, int k, vector<int> expected) {
    vector<int> resHeap = kWeakestRowsHeap(mat, k);
    vector<int> resVert = kWeakestRowsVertical(mat, k);

    cout << label << " -> Heap: ";
    printVec(resHeap);
    cout << ", Vertical: ";
    printVec(resVert);
    cout << "\n";

    if (resHeap != expected || resVert != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;

    failures += runTest("Test 1 (LC Example 1)",
                        {{1, 1, 0, 0, 0},
                         {1, 1, 1, 1, 0},
                         {1, 0, 0, 0, 0},
                         {1, 1, 0, 0, 0},
                         {1, 1, 1, 1, 1}},
                        3, {2, 0, 3});

    failures += runTest("Test 2 (LC Example 2)",
                        {{1, 0, 0, 0},
                         {1, 1, 1, 1},
                         {1, 0, 0, 0},
                         {1, 0, 0, 0}},
                        2, {0, 2});

    failures += runTest("Test 3 (All-Ones Rows)",
                        {{1, 1, 1},
                         {1, 1, 1},
                         {1, 1, 1}},
                        2, {0, 1});

    failures += runTest("Test 4 (All-Zeros Rows)",
                        {{0, 0, 0},
                         {1, 0, 0},
                         {0, 0, 0}},
                        3, {0, 2, 1});

    return failures == 0 ? 0 : 1;
}
