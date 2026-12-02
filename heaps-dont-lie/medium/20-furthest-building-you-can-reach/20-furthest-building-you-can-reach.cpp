#include <iostream>
#include <string>
#include <vector>
using namespace std;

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
        items.push_back(0);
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
};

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
        items.push_back(0);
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
        if (size == 0) return 0;
        int topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return topVal;
    }
};

// Approach 1 (Fastest Optimal): Bounded Min-Heap of Size ladders — O(n log L) time, O(L) space
int furthestBuildingMinHeap(vector<int> heights, int bricks, int ladders) {
    int n = (int)heights.size();
    MinHeap ladderClimbs;
    long long bricksLeft = bricks;

    for (int i = 0; i < n - 1; i++) {
        int diff = heights[i + 1] - heights[i];
        if (diff <= 0) {
            continue;
        }
        ladderClimbs.insert(diff);
        if (ladderClimbs.getSize() > ladders) {
            bricksLeft -= ladderClimbs.extractMin();
        }
        if (bricksLeft < 0) {
            return i;
        }
    }

    return n - 1;
}

// Approach 2 (Alternative): Max-Heap Brick-Reclaim Regret — O(n log n) time, O(n) space
int furthestBuildingMaxHeap(vector<int> heights, int bricks, int ladders) {
    int n = (int)heights.size();
    MaxHeap brickClimbs;
    long long bricksLeft = bricks;
    int laddersLeft = ladders;

    for (int i = 0; i < n - 1; i++) {
        int diff = heights[i + 1] - heights[i];
        if (diff <= 0) {
            continue;
        }
        bricksLeft -= diff;
        brickClimbs.insert(diff);
        if (bricksLeft < 0) {
            if (laddersLeft == 0) {
                return i;
            }
            bricksLeft += brickClimbs.extractMax();
            laddersLeft--;
        }
    }

    return n - 1;
}

int runTest(string label, vector<int> heights, int bricks, int ladders, int expected) {
    int ansMin = furthestBuildingMinHeap(heights, bricks, ladders);
    int ansMax = furthestBuildingMaxHeap(heights, bricks, ladders);

    cout << label << " -> MinHeap: " << ansMin << ", MaxHeap: " << ansMax
         << " (Expected: " << expected << ")\n";

    if (ansMin != expected || ansMax != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", {4, 2, 7, 6, 9, 14, 12}, 5, 1, 4);
    failures += runTest("Test 2 (LC Example 2)", {4, 12, 2, 7, 3, 18, 20, 3, 19}, 10, 2, 7);
    failures += runTest("Test 3 (LC Example 3 - Zero Ladders)", {14, 3, 19, 3}, 17, 0, 3);
    failures += runTest("Test 4 (Zero Bricks & Zero Ladders)", {1, 5, 1, 2}, 0, 0, 0);
    failures += runTest("Test 5 (All Downhill)", {10, 9, 8, 7}, 0, 0, 3);

    return failures == 0 ? 0 : 1;
}
