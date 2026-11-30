#include <iostream>
#define MAX 20
using namespace std;

class TrackedMinHeap {
private:
    int items[MAX];
    int size;
    int maxVal;
    long long sum;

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
            if (s + 1 <= size && items[s + 1] < items[s]) {
                s++;
            }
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
    TrackedMinHeap() {
        size = 0;
        maxVal = 0;
        sum = 0;
    }

    bool insert(int x) {
        if (size >= MAX - 1) return false;
        if (size == 0 || x > maxVal) {
            maxVal = x;
        }
        sum += x;
        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    int extractMin() {
        if (size == 0) return -1;
        int minVal = items[1];
        sum -= minVal;
        items[1] = items[size];
        size--;
        if (size > 0) {
            minHeapify(1);
        } else {
            maxVal = 0;
        }
        return minVal;
    }

    int getMin() {
        if (size == 0) return -1;
        return items[1];
    }

    int getMax() {
        if (size == 0) return -1;
        return maxVal;
    }

    long long getSum() {
        return sum;
    }

    int getSize() {
        return size;
    }
};

int main() {
    TrackedMinHeap h;
    int vals[] = {-10, -25, -5, 40, 12};
    for (int i = 0; i < 5; i++) {
        h.insert(vals[i]);
        cout << "After insert(" << vals[i] << ") -> min=" << h.getMin()
             << ", max=" << h.getMax() << ", sum=" << h.getSum() << "\n";
    }

    while (h.getSize() > 0) {
        int m = h.extractMin();
        cout << "extractMin()=" << m << " -> size=" << h.getSize()
             << ", min=" << h.getMin() << ", max=" << h.getMax()
             << ", sum=" << h.getSum() << "\n";
    }
    return 0;
}
