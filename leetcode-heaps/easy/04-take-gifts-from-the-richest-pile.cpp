#include <iostream>
#include <vector>
using namespace std;

int intSqrt(int n) {
    long long lo = 0;
    long long hi = n;
    long long ans = 0;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (mid * mid <= n) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return (int)ans;
}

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

    bool isEmpty() {
        return size == 0;
    }
};

long long pickGifts(vector<int>& gifts, int k) {
    MaxHeap heap;
    for (int i = 0; i < (int)gifts.size(); i++) {
        heap.insert(gifts[i]);
    }

    for (int step = 0; step < k && !heap.isEmpty(); step++) {
        int richest = heap.extractMax();
        heap.insert(intSqrt(richest));
    }

    long long total = 0;
    while (!heap.isEmpty()) {
        total += heap.extractMax();
    }
    return total;
}

int main() {
    vector<int> g1 = {25, 64, 9, 4, 100};
    cout << "Test 1 (k=4) -> " << pickGifts(g1, 4) << "\n";

    vector<int> g2 = {1, 1, 1, 1};
    cout << "Test 2 (k=4) -> " << pickGifts(g2, 4) << "\n";

    return 0;
}
