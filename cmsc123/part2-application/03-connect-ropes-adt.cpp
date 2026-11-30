#include <iostream>
#define MAX 50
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
            int s = curr * 2;
            if (s + 1 <= size && items[s + 1] < items[s]) s++;
            if (items[s] < x) {
                items[curr] = items[s];
                curr = s;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MinHeap() { size = 0; }
    bool insert(int x) {
        if (size >= MAX - 1) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
    }
    int extractMin() {
        if (size == 0) return -1;
        int m = items[1];
        items[1] = items[size--];
        if (size > 0) minHeapify(1);
        return m;
    }
    int getSize() { return size; }
};

// --- Part 2 Application: Pure MinHeap ADT ---
int minCostToConnectRopes(int ropes[], int n) {
    if (n <= 1) return 0;

    MinHeap h;
    for (int i = 0; i < n; i++) {
        h.insert(ropes[i]);
    }

    int totalCost = 0;
    while (h.getSize() > 1) {
        int first = h.extractMin();
        int second = h.extractMin();
        int cost = first + second;
        totalCost += cost;
        h.insert(cost);
    }

    return totalCost;
}

int main() {
    int r1[] = {4, 3, 2, 6};
    cout << "Test 1 ([4, 3, 2, 6]) -> " << minCostToConnectRopes(r1, 4) << "\n";

    int r2[] = {1, 2, 3, 4, 5};
    cout << "Test 2 ([1, 2, 3, 4, 5]) -> " << minCostToConnectRopes(r2, 5) << "\n";

    int r3[] = {10};
    cout << "Test 3 ([10]) -> " << minCostToConnectRopes(r3, 1) << "\n";

    return 0;
}
