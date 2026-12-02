#include <iostream>
#define MAX 1024
#define HASH_CAP 4099
using namespace std;

class MaxHeap {
private:
    int items[MAX];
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
        size = 0;
    }

    bool insert(int x) {
        if (size >= MAX - 1) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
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

    bool isEmpty() {
        return size == 0;
    }
};

class MinHeap {
private:
    int items[MAX];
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
        size = 0;
    }

    bool insert(int x) {
        if (size >= MAX - 1) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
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

    bool isEmpty() {
        return size == 0;
    }
};

struct LazySlot {
    int key;
    int count;
    bool occupied;
};

class LazyMap {
private:
    LazySlot table[HASH_CAP];

    int hashKey(int key) {
        unsigned long long h = (unsigned long long)(unsigned int)key * 2654435761ULL;
        return (int)(h % (unsigned long long)HASH_CAP);
    }

public:
    LazyMap() {
        for (int i = 0; i < HASH_CAP; i++) {
            table[i].key = 0;
            table[i].count = 0;
            table[i].occupied = false;
        }
    }

    void add(int key, int delta) {
        int pos = hashKey(key);
        while (table[pos].occupied && table[pos].key != key) {
            pos++;
            if (pos == HASH_CAP) pos = 0;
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
            if (pos == HASH_CAP) pos = 0;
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

// Approach 1 (Fastest Optimal): Raw-Array Two Heaps + LazyMap — O(n log n) time, O(n) space
int medianSlidingWindowHeaps(int nums[], int n, int k, double out[]) {
    if (n <= 0 || k <= 0 || k > n) return 0;

    MaxHeap lo;
    MinHeap hi;
    LazyMap delayed;

    for (int i = 0; i < k; i++) {
        lo.insert(nums[i]);
    }
    for (int i = 0; i < k / 2; i++) {
        hi.insert(lo.extractMax());
    }

    int outLen = 0;
    out[outLen++] = computeMedian(lo, hi, k);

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

        out[outLen++] = computeMedian(lo, hi, k);
    }

    return outLen;
}

int lowerBoundPos(int win[], int len, int target) {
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

double windowMedian(int win[], int k) {
    if (k % 2 == 1) {
        return (double)win[k / 2];
    }
    return ((double)((long long)win[k / 2 - 1] + (long long)win[k / 2])) / 2.0;
}

// Approach 2 (Baseline): Raw-Array Sorted Window + Binary Search Shift — O(n * k) time, O(k) space
int medianSlidingWindowSorted(int nums[], int n, int k, double out[]) {
    if (n <= 0 || k <= 0 || k > n) return 0;

    int win[MAX];
    int winLen = 0;
    for (int i = 0; i < k; i++) {
        int pos = lowerBoundPos(win, winLen, nums[i]);
        for (int j = winLen; j > pos; j--) {
            win[j] = win[j - 1];
        }
        win[pos] = nums[i];
        winLen++;
    }

    int outLen = 0;
    out[outLen++] = windowMedian(win, k);

    for (int i = k; i < n; i++) {
        int outPos = lowerBoundPos(win, k, nums[i - k]);
        for (int j = outPos; j < k - 1; j++) {
            win[j] = win[j + 1];
        }
        int inPos = lowerBoundPos(win, k - 1, nums[i]);
        for (int j = k - 1; j > inPos; j--) {
            win[j] = win[j - 1];
        }
        win[inPos] = nums[i];
        out[outLen++] = windowMedian(win, k);
    }

    return outLen;
}

double absDiff(double a, double b) {
    return a > b ? a - b : b - a;
}

void printDoubles(double arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << arr[i];
    }
    cout << "]";
}

int verifyCase(int nums[], int n, int k) {
    double outHeaps[MAX];
    double outSorted[MAX];
    int lenH = medianSlidingWindowHeaps(nums, n, k, outHeaps);
    int lenS = medianSlidingWindowSorted(nums, n, k, outSorted);

    cout << "\n  Heaps : ";
    printDoubles(outHeaps, lenH);
    cout << "\n  Sorted: ";
    printDoubles(outSorted, lenS);
    cout << "\n";

    if (lenH != lenS) return 1;
    for (int i = 0; i < lenH; i++) {
        if (absDiff(outHeaps[i], outSorted[i]) > 1e-9) {
            return 1;
        }
    }
    return 0;
}

int main() {
    int failures = 0;

    int t1[] = {1, 3, -1, -3, 5, 3, 6, 7};
    cout << "Test 1 (LC Example 1)";
    failures += verifyCase(t1, 8, 3);

    int t2[] = {1, 2, 3, 4, 2, 3, 1, 4, 2};
    cout << "Test 2 (LC Example 2 - Duplicates)";
    failures += verifyCase(t2, 9, 3);

    int t3[] = {2147483647, 2147483647};
    cout << "Test 3 (INT_MAX Overflow Guard)";
    failures += verifyCase(t3, 2, 2);

    int t4[] = {2, 2, 2, 3, 5};
    cout << "Test 4 (Boundary Duplicate Shift)";
    failures += verifyCase(t4, 5, 4);

    int t5[] = {5, -2, 8, 0};
    cout << "Test 5 (Window Size 1)";
    failures += verifyCase(t5, 4, 1);

    int t6[] = {5, 5, 5, 5};
    cout << "Test 6 (All Equal Even Window)";
    failures += verifyCase(t6, 4, 2);

    return failures == 0 ? 0 : 1;
}
