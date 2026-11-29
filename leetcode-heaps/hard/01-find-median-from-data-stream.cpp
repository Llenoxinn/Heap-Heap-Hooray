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

    int getMax() {
        return items[1];
    }

    int extractMax() {
        int top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return top;
    }

    int getSize() {
        return size;
    }
};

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
        return items[1];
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

class MedianFinder {
private:
    MaxHeap lower;
    MinHeap upper;

public:
    void addNum(int num) {
        lower.insert(num);
        upper.insert(lower.extractMax());
        if (upper.getSize() > lower.getSize()) {
            lower.insert(upper.extractMin());
        }
    }

    double findMedian() {
        if (lower.getSize() > upper.getSize()) {
            return (double)lower.getMax();
        }
        return (lower.getMax() + upper.getMin()) / 2.0;
    }
};

int main() {
    MedianFinder mf;
    mf.addNum(1);
    mf.addNum(2);
    cout << "After [1, 2], median = " << mf.findMedian() << "\n";
    mf.addNum(3);
    cout << "After [1, 2, 3], median = " << mf.findMedian() << "\n";
    mf.addNum(10);
    cout << "After [1, 2, 3, 10], median = " << mf.findMedian() << "\n";
    mf.addNum(5);
    cout << "After [1, 2, 3, 10, 5], median = " << mf.findMedian() << "\n";
    return 0;
}
