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

int lastStoneWeight(vector<int>& stones) {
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

    return heap.getSize() == 1 ? heap.extractMax() : 0;
}

int main() {
    vector<int> s1 = {2, 7, 4, 1, 8, 1};
    cout << "Test 1 ([2, 7, 4, 1, 8, 1]) -> " << lastStoneWeight(s1) << "\n";

    vector<int> s2 = {1};
    cout << "Test 2 ([1]) -> " << lastStoneWeight(s2) << "\n";

    vector<int> s3 = {5, 5};
    cout << "Test 3 ([5, 5]) -> " << lastStoneWeight(s3) << "\n";

    return 0;
}
