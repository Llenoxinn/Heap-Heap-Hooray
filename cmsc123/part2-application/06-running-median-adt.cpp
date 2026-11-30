#include <iostream>
#define MAX 50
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
            int l = curr * 2;
            if (l + 1 <= size && items[l + 1] > items[l]) l++;
            if (items[l] > x) {
                items[curr] = items[l];
                curr = l;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MaxHeap() { size = 0; }
    bool insert(int x) {
        if (size >= MAX - 1) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
    }
    int getMax() { return items[1]; }
    int extractMax() {
        int m = items[1];
        items[1] = items[size--];
        if (size > 0) maxHeapify(1);
        return m;
    }
    int getSize() { return size; }
};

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
    int getMin() { return items[1]; }
    int extractMin() {
        int m = items[1];
        items[1] = items[size--];
        if (size > 0) minHeapify(1);
        return m;
    }
    int getSize() { return size; }
};

// --- Part 2 Application: Uses ONLY Public MaxHeap & MinHeap ADTs ---
class StreamMedian {
private:
    MaxHeap lower;
    MinHeap upper;

public:
    void addNumber(int x) {
        lower.insert(x);
        upper.insert(lower.extractMax());
        if (upper.getSize() > lower.getSize()) {
            lower.insert(upper.extractMin());
        }
    }

    double getMedian() {
        if (lower.getSize() > upper.getSize()) {
            return (double)lower.getMax();
        }
        return (lower.getMax() + upper.getMin()) / 2.0;
    }
};

int main() {
    StreamMedian sm;
    int stream[] = {5, 15, 1, 3, 8, 7};
    for (int i = 0; i < 6; i++) {
        sm.addNumber(stream[i]);
        cout << "After adding " << stream[i] << " -> median = " << sm.getMedian() << "\n";
    }
    return 0;
}
