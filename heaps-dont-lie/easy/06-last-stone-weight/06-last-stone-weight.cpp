#include <iostream>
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

// Approach 1: Custom Max-Heap Simulation — O(n log n) time, O(n) space
int lastStoneWeightHeap(vector<int> stones) {
    MaxHeap heap;
    for (int i = 0; i < (int)stones.size(); i++) {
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

// Approach 2: Bucket Counting Sweep (Optimal for bounded weights) — O(n + W) time, O(W) space
int lastStoneWeightBucket(vector<int> stones) {
    if (stones.empty()) {
        return 0;
    }

    int maxW = 0;
    for (int i = 0; i < (int)stones.size(); i++) {
        if (stones[i] > maxW) {
            maxW = stones[i];
        }
    }

    if (maxW > 100000) {
        return lastStoneWeightHeap(stones);
    }

    vector<int> bucket(maxW + 1, 0);
    for (int i = 0; i < (int)stones.size(); i++) {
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

int runTest(string label, vector<int> stones, int expected) {
    int ansHeap = lastStoneWeightHeap(stones);
    int ansBucket = lastStoneWeightBucket(stones);

    cout << label << " -> Heap: " << ansHeap << ", Bucket: " << ansBucket
         << " (Expected: " << expected << ")\n";

    if (ansHeap != expected || ansBucket != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", {2, 7, 4, 1, 8, 1}, 1);
    failures += runTest("Test 2 (Single Stone)", {1}, 1);
    failures += runTest("Test 3 (Equal Pair)", {5, 5}, 0);
    failures += runTest("Test 4 (Carry Smashes Multiple)", {10, 4, 4}, 2);
    failures += runTest("Test 5 (All Cancel Chain)", {9, 3, 2, 10}, 0);

    return failures == 0 ? 0 : 1;
}
