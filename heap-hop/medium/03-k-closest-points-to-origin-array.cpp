#include <iostream>
#define MAX 200
using namespace std;

struct PointItem {
    int x;
    int y;
    long long distSq;
};

class MaxHeap {
private:
    PointItem items[MAX];
    int size;

    void heapifyUp(int curr) {
        PointItem p = items[curr];
        while (curr / 2 > 0 && p.distSq > items[curr / 2].distSq) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = p;
    }

    void maxHeapify(int curr) {
        PointItem p = items[curr];
        while (curr * 2 <= size) {
            int largest = curr * 2;
            if (largest + 1 <= size && items[largest + 1].distSq > items[largest].distSq) {
                largest++;
            }
            if (items[largest].distSq > p.distSq) {
                items[curr] = items[largest];
                curr = largest;
            } else {
                break;
            }
        }
        items[curr] = p;
    }

public:
    MaxHeap() {
        size = 0;
    }

    bool insert(PointItem p) {
        if (size < MAX - 1) {
            items[++size] = p;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    PointItem extractMax() {
        PointItem top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return top;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return size == 0;
    }
};

void kClosest(int xs[], int ys[], int n, int k, PointItem out[], int& outCount) {
    MaxHeap heap;
    for (int i = 0; i < n; i++) {
        long long x = xs[i];
        long long y = ys[i];
        heap.insert({xs[i], ys[i], x * x + y * y});
        if (heap.getSize() > k) {
            heap.extractMax();
        }
    }

    outCount = 0;
    while (!heap.isEmpty()) {
        out[outCount++] = heap.extractMax();
    }
}

int main() {
    int xs[] = {3, 5, -2};
    int ys[] = {3, -1, 4};
    PointItem ans[MAX];
    int ansCount = 0;

    kClosest(xs, ys, 3, 2, ans, ansCount);

    cout << "2 closest points: [";
    for (int i = 0; i < ansCount; i++) {
        cout << "[" << ans[i].x << ", " << ans[i].y << "]";
        if (i + 1 < ansCount) cout << ", ";
    }
    cout << "]\n";

    return 0;
}
