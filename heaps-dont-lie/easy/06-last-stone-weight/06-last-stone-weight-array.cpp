#include <iostream>
#define MAX 1024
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
        if (size >= MAX - 1) {
            return false;
        }
        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    int extractMax() {
        if (size == 0) {
            return 0;
        }
        int topVal = items[1];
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

// Approach 1: Raw-Array Max-Heap Simulation — O(n log n) time, O(n) space
int lastStoneWeightHeap(int stones[], int n) {
    MaxHeap heap;
    for (int i = 0; i < n; i++) {
        heap.insert(stones[i]);
    }

    while (heap.getSize() > 1) {
        int y = heap.extractMax();
        int x = heap.extractMax();
        if (y != x) {
            heap.insert(y - x);
        }
    }

    return heap.isEmpty() ? 0 : heap.extractMax();
}

// Approach 2: Raw-Array Bucket Counting Sweep — O(n + W) time, O(W) space
int lastStoneWeightBucket(int stones[], int n) {
    if (n <= 0) {
        return 0;
    }

    int maxW = 0;
    for (int i = 0; i < n; i++) {
        if (stones[i] > maxW) {
            maxW = stones[i];
        }
    }

    if (maxW >= MAX) {
        return lastStoneWeightHeap(stones, n);
    }

    int bucket[MAX];
    for (int i = 0; i <= maxW; i++) {
        bucket[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        bucket[stones[i]]++;
    }

    int carry = 0;
    for (int w = maxW; w >= 1; w--) {
        while (bucket[w] > 0) {
            if (carry == 0) {
                bucket[w] %= 2;
                if (bucket[w] == 1) {
                    carry = w;
                    bucket[w] = 0;
                }
            } else {
                bucket[w]--;
                int diff = carry - w;
                if (diff <= w) {
                    if (diff > 0) {
                        bucket[diff]++;
                    }
                    carry = 0;
                } else {
                    carry = diff;
                }
            }
        }
    }

    return carry;
}

int verifyCase(int stones[], int n, int expected) {
    int ansHeap = lastStoneWeightHeap(stones, n);
    int ansBucket = lastStoneWeightBucket(stones, n);
    cout << "Heap: " << ansHeap << ", Bucket: " << ansBucket
         << " (Expected: " << expected << ")\n";
    return (ansHeap == expected && ansBucket == expected) ? 0 : 1;
}

int main() {
    int failures = 0;

    int t1[] = {2, 7, 4, 1, 8, 1};
    cout << "Test 1 (LC Example 1) -> ";
    failures += verifyCase(t1, 6, 1);

    int t2[] = {1};
    cout << "Test 2 (Single Stone) -> ";
    failures += verifyCase(t2, 1, 1);

    int t3[] = {5, 5};
    cout << "Test 3 (Equal Pair) -> ";
    failures += verifyCase(t3, 2, 0);

    int t4[] = {10, 4, 4};
    cout << "Test 4 (Carry Smashes Multiple) -> ";
    failures += verifyCase(t4, 3, 2);

    int t5[] = {9, 3, 2, 10};
    cout << "Test 5 (All Cancel Chain) -> ";
    failures += verifyCase(t5, 4, 0);

    return failures == 0 ? 0 : 1;
}
