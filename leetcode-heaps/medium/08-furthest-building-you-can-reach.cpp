#include <iostream>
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
        items.push_back(0);
        size = 0;
    }

    void insert(int val) {
        if (size + 1 < (int)items.size()) {
            items[++size] = val;
        } else {
            items.push_back(val);
            size++;
        }
        heapifyUp(size);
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

int furthestBuilding(vector<int>& heights, int bricks, int ladders) {
    MinHeap ladderClimbs;
    int n = (int)heights.size();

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
    vector<int> h1 = {4, 2, 7, 6, 9, 14, 12};
    cout << "Test 1 -> " << furthestBuilding(h1, 5, 1) << "\n";

    vector<int> h2 = {4, 12, 2, 7, 3, 18, 20, 3, 19};
    cout << "Test 2 -> " << furthestBuilding(h2, 10, 2) << "\n";

    return 0;
}
