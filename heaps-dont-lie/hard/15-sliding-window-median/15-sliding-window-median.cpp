#include <cmath>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class MaxHeap {
private:
    vector<int> items;
    int size;

    void heapifyUp(int curr) {
        int x = items[curr];
        while (curr / 2 > 0 && x > items[curr / 2]) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void maxHeapify(int curr) {
        int x = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && items[child + 1] > items[child]) {
                child++;
            }
            if (items[child] > x) {
                items[curr] = items[child];
                curr = child;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MaxHeap() {
        items.push_back(0); // 1-indexed sentinel
        size = 0;
    }

    void insert(int x) {
        size++;
        if (size < (int)items.size()) {
            items[size] = x;
        } else {
            items.push_back(x);
        }
        heapifyUp(size);
    }

    int top() {
        return size == 0 ? 0 : items[1];
    }

    int extractMax() {
        if (size == 0) return 0;
        int topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return topVal;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return size == 0;
    }
};

class MinHeap {
private:
    vector<int> items;
    int size;

    void heapifyUp(int curr) {
        int x = items[curr];
        while (curr / 2 > 0 && x < items[curr / 2]) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        int x = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && items[child + 1] < items[child]) {
                child++;
            }
            if (items[child] < x) {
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
        items.push_back(0); // 1-indexed sentinel
        size = 0;
    }

    void insert(int x) {
        size++;
        if (size < (int)items.size()) {
            items[size] = x;
        } else {
            items.push_back(x);
        }
        heapifyUp(size);
    }

    int top() {
        return size == 0 ? 0 : items[1];
    }

    int extractMin() {
        if (size == 0) return 0;
        int topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return topVal;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return size == 0;
    }
};

struct LazySlot {
    int key;
    int count;
    bool occupied;
};

// From-scratch open-addressing linear-probing map for lazy deletion counts
class LazyMap {
private:
    vector<LazySlot> table;
    int cap;

    int hashKey(int key) {
        unsigned long long h = (unsigned long long)(unsigned int)key * 2654435761ULL;
        return (int)(h % (unsigned long long)cap);
    }

public:
    LazyMap(int n) {
        cap = n * 4 + 17;
        table.assign(cap, {0, 0, false});
    }

    void add(int key, int delta) {
        int pos = hashKey(key);
        while (table[pos].occupied && table[pos].key != key) {
            pos++;
            if (pos == cap) pos = 0;
        }
        if (!table[pos].occupied) {
            table[pos].occupied = true;
            table[pos].key = key;
            table[pos].count = delta;
        } else {
            table[pos].count += delta;
        }
    }

    int get(int key) {
        int pos = hashKey(key);
        while (table[pos].occupied) {
            if (table[pos].key == key) {
                return table[pos].count;
            }
            pos++;
            if (pos == cap) pos = 0;
        }
        return 0;
    }
};

void pruneLo(MaxHeap& lo, LazyMap& delayed) {
    while (!lo.isEmpty() && delayed.get(lo.top()) > 0) {
        int val = lo.extractMax();
        delayed.add(val, -1);
    }
}

void pruneHi(MinHeap& hi, LazyMap& delayed) {
    while (!hi.isEmpty() && delayed.get(hi.top()) > 0) {
        int val = hi.extractMin();
        delayed.add(val, -1);
    }
}

double computeMedian(MaxHeap& lo, MinHeap& hi, int k) {
    if (k % 2 == 1) {
        return (double)lo.top();
    }
    return ((double)((long long)lo.top() + (long long)hi.top())) / 2.0;
}

// Approach 1 (Fastest Optimal): Two Heaps + Lazy Deletion — O(n log n) time, O(n) space
vector<double> medianSlidingWindowHeaps(vector<int> nums, int k) {
    vector<double> result;
    int n = (int)nums.size();
    if (n == 0 || k <= 0 || k > n) return result;

    MaxHeap lo;
    MinHeap hi;
    LazyMap delayed(n);

    for (int i = 0; i < k; i++) {
        lo.insert(nums[i]);
    }
    for (int i = 0; i < k / 2; i++) {
        hi.insert(lo.extractMax());
    }

    result.push_back(computeMedian(lo, hi, k));

    for (int i = k; i < n; i++) {
        int outVal = nums[i - k];
        int inVal = nums[i];
        int balance = 0;

        delayed.add(outVal, 1);
        if (outVal <= lo.top()) {
            balance--;
        } else {
            balance++;
        }

        if (!lo.isEmpty() && inVal <= lo.top()) {
            lo.insert(inVal);
            balance++;
        } else {
            hi.insert(inVal);
            balance--;
        }

        if (balance < 0) {
            lo.insert(hi.extractMin());
        } else if (balance > 0) {
            hi.insert(lo.extractMax());
        }

        pruneLo(lo, delayed);
        pruneHi(hi, delayed);

        result.push_back(computeMedian(lo, hi, k));
    }

    return result;
}

int lowerBoundPos(vector<int>& win, int len, int target) {
    int lo = 0;
    int hi = len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (win[mid] < target) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

// Approach 2 (Baseline): Sorted Window + Binary Search Shift — O(n * k) time, O(k) space
vector<double> medianSlidingWindowSorted(vector<int> nums, int k) {
    vector<double> result;
    int n = (int)nums.size();
    if (n == 0 || k <= 0 || k > n) return result;

    vector<int> win;
    for (int i = 0; i < k; i++) {
        int pos = lowerBoundPos(win, (int)win.size(), nums[i]);
        win.insert(win.begin() + pos, nums[i]);
    }

    auto getWinMedian = [](vector<int>& w, int winSize) {
        if (winSize % 2 == 1) return (double)w[winSize / 2];
        return ((double)((long long)w[winSize / 2 - 1] + (long long)w[winSize / 2])) / 2.0;
    };

    result.push_back(getWinMedian(win, k));

    for (int i = k; i < n; i++) {
        int outPos = lowerBoundPos(win, k, nums[i - k]);
        win.erase(win.begin() + outPos);
        int inPos = lowerBoundPos(win, k - 1, nums[i]);
        win.insert(win.begin() + inPos, nums[i]);
        result.push_back(getWinMedian(win, k));
    }

    return result;
}

void printDoubles(vector<double> v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

int runTest(string label, vector<int> nums, int k) {
    vector<double> ansHeaps = medianSlidingWindowHeaps(nums, k);
    vector<double> ansSorted = medianSlidingWindowSorted(nums, k);

    cout << label << "\n  Heaps : ";
    printDoubles(ansHeaps);
    cout << "\n  Sorted: ";
    printDoubles(ansSorted);
    cout << "\n";

    if (ansHeaps.size() != ansSorted.size()) {
        cout << "  SIZE MISMATCH!\n";
        return 1;
    }
    for (int i = 0; i < (int)ansHeaps.size(); i++) {
        if (fabs(ansHeaps[i] - ansSorted[i]) > 1e-9) {
            cout << "  VALUE MISMATCH at index " << i << "!\n";
            return 1;
        }
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", {1, 3, -1, -3, 5, 3, 6, 7}, 3);
    failures += runTest("Test 2 (LC Example 2 - Duplicates)", {1, 2, 3, 4, 2, 3, 1, 4, 2}, 3);
    failures += runTest("Test 3 (INT_MAX Overflow Guard)", {2147483647, 2147483647}, 2);
    failures += runTest("Test 4 (Boundary Duplicate Shift)", {2, 2, 2, 3, 5}, 4);
    failures += runTest("Test 5 (Window Size 1)", {5, -2, 8, 0}, 1);
    failures += runTest("Test 6 (All Equal Even Window)", {5, 5, 5, 5}, 2);

    return failures == 0 ? 0 : 1;
}
