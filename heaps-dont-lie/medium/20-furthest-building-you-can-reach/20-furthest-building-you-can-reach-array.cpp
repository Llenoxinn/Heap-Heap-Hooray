#include <iostream>
#define MAX 1024
using namespace std;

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
int furthestBuildingMinHeap(int heights[], int n, int bricks, int ladders) {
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
int furthestBuildingMaxHeap(int heights[], int n, int bricks, int ladders) {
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

int verifyCase(int heights[], int n, int bricks, int ladders, int expected) {
    int ansMin = furthestBuildingMinHeap(heights, n, bricks, ladders);
    int ansMax = furthestBuildingMaxHeap(heights, n, bricks, ladders);
    cout << "MinHeap: " << ansMin << ", MaxHeap: " << ansMax
         << " (Expected: " << expected << ")\n";
    return (ansMin == expected && ansMax == expected) ? 0 : 1;
}

int main() {
    int failures = 0;

    int h1[] = {4, 2, 7, 6, 9, 14, 12};
    cout << "Test 1 (LC Example 1) -> ";
    failures += verifyCase(h1, 7, 5, 1, 4);

    int h2[] = {4, 12, 2, 7, 3, 18, 20, 3, 19};
    cout << "Test 2 (LC Example 2) -> ";
    failures += verifyCase(h2, 9, 10, 2, 7);

    int h3[] = {14, 3, 19, 3};
    cout << "Test 3 (LC Example 3 - Zero Ladders) -> ";
    failures += verifyCase(h3, 4, 17, 0, 3);

    int h4[] = {1, 5, 1, 2};
    cout << "Test 4 (Zero Bricks & Zero Ladders) -> ";
    failures += verifyCase(h4, 4, 0, 0, 0);

    int h5[] = {10, 9, 8, 7};
    cout << "Test 5 (All Downhill) -> ";
    failures += verifyCase(h5, 4, 0, 0, 3);

    return failures == 0 ? 0 : 1;
}
