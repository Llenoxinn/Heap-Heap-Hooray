#include <iostream>
#define MAX 200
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
            int smallest = curr * 2;
            if (smallest + 1 <= size && items[smallest + 1] < items[smallest]) {
                smallest++;
            }
            if (items[smallest] < x) {
                items[curr] = items[smallest];
                curr = smallest;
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

    bool insert(int val) {
        if (size < MAX - 1) {
            items[++size] = val;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    int extractMin() {
        int top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }

    int getSize() {
        return size;
    }
};

int furthestBuilding(int heights[], int n, int bricks, int ladders) {
    MinHeap ladderClimbs;

    for (int i = 0; i + 1 < n; i++) {
        int diff = heights[i + 1] - heights[i];
        if (diff <= 0) continue;

        ladderClimbs.insert(diff);
        if (ladderClimbs.getSize() > ladders) {
            bricks -= ladderClimbs.extractMin();
        }
        if (bricks < 0) return i;
    }
    return n - 1;
}

int main() {
    int h1[] = {4, 2, 7, 6, 9, 14, 12};
    cout << "Test 1 -> " << furthestBuilding(h1, 7, 5, 1) << "\n";

    int h2[] = {4, 12, 2, 7, 3, 18, 20, 3, 19};
    cout << "Test 2 -> " << furthestBuilding(h2, 9, 10, 2) << "\n";

    return 0;
}
