#include <iostream>
#include <vector>
using namespace std;

long long floorSqrt(long long x) {
    if (x <= 1) {
        return x;
    }
    long long lo = 1;
    long long hi = x;
    long long ans = 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (mid <= x / mid) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

class MaxHeap {
private:
    vector<long long> items;
    int size;

    void heapifyUp(int curr) {
        long long x = items[curr];
        while (curr / 2 > 0 && x > items[curr / 2]) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void maxHeapify(int curr) {
        long long x = items[curr];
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

    void buildFromArray(vector<int> arr) {
        items.clear();
        items.push_back(0);
        size = (int)arr.size();
        for (int i = 0; i < size; i++) {
            items.push_back((long long)arr[i]);
        }
        for (int i = size / 2; i >= 1; i--) {
            maxHeapify(i);
        }
    }

    void insert(long long x) {
        size++;
        if (size < (int)items.size()) {
            items[size] = x;
        } else {
            items.push_back(x);
        }
        heapifyUp(size);
    }

    long long getMax() {
        if (size == 0) {
            return 0;
        }
        return items[1];
    }

    long long extractMax() {
        if (size == 0) {
            return 0;
        }
        long long topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) {
            maxHeapify(1);
        }
        return topVal;
    }

    void replaceMax(long long newVal) {
        if (size == 0) {
            return;
        }
        items[1] = newVal;
        maxHeapify(1);
    }

    long long sumRemaining() {
        long long total = 0;
        for (int i = 1; i <= size; i++) {
            total += items[i];
        }
        return total;
    }

    bool isEmpty() {
        return size == 0;
    }
};

// Approach 1: Incremental MaxHeap (insert + extractMax + insert) — O((n + k) log n)
long long pickGiftsHeap(vector<int> gifts, int k) {
    MaxHeap heap;
    for (int i = 0; i < (int)gifts.size(); i++) {
        heap.insert((long long)gifts[i]);
    }

    for (int step = 0; step < k; step++) {
        if (heap.isEmpty()) break;
        long long richest = heap.extractMax();
        heap.insert(floorSqrt(richest));
    }

    return heap.sumRemaining();
}

// Approach 2: Optimal Floyd O(n) buildHeap + in-place replaceMax + <=1 early break — O(n + k log n)
long long pickGiftsOptimal(vector<int> gifts, int k) {
    if (gifts.empty()) return 0;
    MaxHeap heap;
    heap.buildFromArray(gifts);

    for (int step = 0; step < k; step++) {
        long long richest = heap.getMax();
        if (richest <= 1) {
            break;
        }
        heap.replaceMax(floorSqrt(richest));
    }

    return heap.sumRemaining();
}

int runTest(string label, vector<int> gifts, int k, long long expected) {
    long long ansHeap = pickGiftsHeap(gifts, k);
    long long ansOpt = pickGiftsOptimal(gifts, k);

    cout << label << " -> Heap: " << ansHeap << ", Optimal: " << ansOpt
         << " (Expected: " << expected << ")\n";

    if (ansHeap != expected || ansOpt != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", {25, 64, 9, 4, 100}, 4, 29);
    failures += runTest("Test 2 (All Ones Early Exit)", {1, 1, 1, 1}, 4, 4);
    failures += runTest("Test 3 (Large Values Overflow Guard)", {1000000000, 1000000000}, 2, 63244);
    failures += runTest("Test 4 (Zero Seconds)", {10, 20, 30}, 0, 60);

    return failures == 0 ? 0 : 1;
}
