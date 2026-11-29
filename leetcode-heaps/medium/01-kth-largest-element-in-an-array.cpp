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

    int getMin() {
        if (size == 0) return -1;
        return items[1];
    }

    int extractMin() {
        if (size == 0) return -1;
        int minVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return minVal;
    }

    int getSize() {
        return size;
    }
};

int findKthLargest(vector<int>& nums, int k) {
    MinHeap heap;
    for (int i = 0; i < (int)nums.size(); i++) {
        heap.insert(nums[i]);
        if (heap.getSize() > k) {
            heap.extractMin();
        }
    }
    return heap.getMin();
}

int main() {
    vector<int> a = {3, 2, 1, 5, 6, 4};
    cout << "Test 1 (k=2) -> " << findKthLargest(a, 2) << "\n";

    vector<int> b = {3, 2, 3, 1, 2, 4, 5, 5, 6};
    cout << "Test 2 (k=4) -> " << findKthLargest(b, 4) << "\n";

    return 0;
}
