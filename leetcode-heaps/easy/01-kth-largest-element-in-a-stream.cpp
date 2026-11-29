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
        items.push_back(0); // 1-indexed sentinel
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

class KthLargest {
private:
    int k;
    MinHeap heap;

public:
    KthLargest(int kVal, vector<int>& nums) {
        k = kVal;
        for (int i = 0; i < (int)nums.size(); i++) {
            add(nums[i]);
        }
    }

    int add(int val) {
        heap.insert(val);
        if (heap.getSize() > k) {
            heap.extractMin();
        }
        return heap.getMin();
    }
};

int main() {
    vector<int> init = {4, 5, 8, 2};
    KthLargest stream(3, init);

    int incoming[] = {3, 5, 10, 9, 4};
    for (int i = 0; i < 5; i++) {
        cout << "add(" << incoming[i] << ") -> " << stream.add(incoming[i]) << "\n";
    }
    return 0;
}
