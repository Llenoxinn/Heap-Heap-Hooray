#include <iostream>
#define MAX 200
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
            int largest = curr * 2;
            if (largest + 1 <= size && items[largest + 1] > items[largest]) {
                largest++;
            }
            if (items[largest] > x) {
                items[curr] = items[largest];
                curr = largest;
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

    bool insert(int val) {
        if (size < MAX - 1) {
            items[++size] = val;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    int extractMax() {
        if (size == 0) return 0;
        int maxVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return maxVal;
    }

    int getSize() {
        return size;
    }
};

int lastStoneWeight(int stones[], int n) {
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

    return heap.getSize() == 1 ? heap.extractMax() : 0;
}

int main() {
    int s1[] = {2, 7, 4, 1, 8, 1};
    cout << "Test 1 ([2, 7, 4, 1, 8, 1]) -> " << lastStoneWeight(s1, 6) << "\n";

    int s2[] = {1};
    cout << "Test 2 ([1]) -> " << lastStoneWeight(s2, 1) << "\n";

    int s3[] = {5, 5};
    cout << "Test 3 ([5, 5]) -> " << lastStoneWeight(s3, 2) << "\n";

    return 0;
}
