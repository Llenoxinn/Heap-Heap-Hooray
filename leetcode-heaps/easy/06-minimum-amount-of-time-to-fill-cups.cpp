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
        int top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return top;
    }

    bool isEmpty() {
        return size == 0;
    }
};

int fillCups(vector<int>& amount) {
    MaxHeap heap;
    for (int i = 0; i < (int)amount.size(); i++) {
        if (amount[i] > 0) heap.insert(amount[i]);
    }

    int seconds = 0;
    while (!heap.isEmpty()) {
        int first = heap.extractMax() - 1;
        int second = 0;
        if (!heap.isEmpty()) {
            second = heap.extractMax() - 1;
        }
        if (first > 0) heap.insert(first);
        if (second > 0) heap.insert(second);
        seconds++;
    }
    return seconds;
}

int main() {
    vector<int> a1 = {1, 4, 2};
    cout << "Test 1 ([1, 4, 2]) -> " << fillCups(a1) << "\n";

    vector<int> a2 = {5, 4, 4};
    cout << "Test 2 ([5, 4, 4]) -> " << fillCups(a2) << "\n";

    vector<int> a3 = {5, 0, 0};
    cout << "Test 3 ([5, 0, 0]) -> " << fillCups(a3) << "\n";

    return 0;
}
