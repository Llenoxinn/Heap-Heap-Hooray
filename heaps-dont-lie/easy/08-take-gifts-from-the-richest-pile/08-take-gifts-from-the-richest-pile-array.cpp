#include <iostream>
#define MAX 1024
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
    long long items[MAX];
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
        size = 0;
    }

    void buildFromArray(int arr[], int n) {
        size = 0;
        for (int i = 0; i < n && size < MAX - 1; i++) {
            items[++size] = (long long)arr[i];
        }
        for (int i = size / 2; i >= 1; i--) {
            maxHeapify(i);
        }
    }

    bool insert(long long x) {
        if (size >= MAX - 1) {
            return false;
        }
        items[++size] = x;
        heapifyUp(size);
        return true;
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

// Approach 1: Incremental MaxHeap — O((n + k) log n)
long long pickGiftsHeap(int gifts[], int n, int k) {
    MaxHeap heap;
    for (int i = 0; i < n; i++) {
        heap.insert((long long)gifts[i]);
    }

    for (int step = 0; step < k; step++) {
        if (heap.isEmpty()) break;
        long long richest = heap.extractMax();
        heap.insert(floorSqrt(richest));
    }

    return heap.sumRemaining();
}

// Approach 2: Floyd O(n) buildHeap + in-place replaceMax — O(n + k log n)
long long pickGiftsOptimal(int gifts[], int n, int k) {
    if (n <= 0) return 0;
    MaxHeap heap;
    heap.buildFromArray(gifts, n);

    for (int step = 0; step < k; step++) {
        long long richest = heap.getMax();
        if (richest <= 1) {
            break;
        }
        heap.replaceMax(floorSqrt(richest));
    }

    return heap.sumRemaining();
}

int verifyCase(int gifts[], int n, int k, long long expected) {
    long long ansHeap = pickGiftsHeap(gifts, n, k);
    long long ansOpt = pickGiftsOptimal(gifts, n, k);
    cout << "Heap: " << ansHeap << ", Optimal: " << ansOpt
         << " (Expected: " << expected << ")\n";
    return (ansHeap == expected && ansOpt == expected) ? 0 : 1;
}

int main() {
    int failures = 0;

    int t1[] = {25, 64, 9, 4, 100};
    cout << "Test 1 (LC Example 1) -> ";
    failures += verifyCase(t1, 5, 4, 29);

    int t2[] = {1, 1, 1, 1};
    cout << "Test 2 (All Ones Early Exit) -> ";
    failures += verifyCase(t2, 4, 4, 4);

    int t3[] = {1000000000, 1000000000};
    cout << "Test 3 (Large Values Overflow Guard) -> ";
    failures += verifyCase(t3, 2, 2, 63244);

    int t4[] = {10, 20, 30};
    cout << "Test 4 (Zero Seconds) -> ";
    failures += verifyCase(t4, 3, 0, 60);

    return failures == 0 ? 0 : 1;
}
