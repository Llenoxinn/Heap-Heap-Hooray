#include <iostream>
#define MAX 200
using namespace std;

struct FreqItem {
    int val;
    int freq;
};

class MinHeap {
private:
    FreqItem items[MAX];
    int size;

    void heapifyUp(int curr) {
        FreqItem x = items[curr];
        while (curr / 2 > 0 && x.freq < items[curr / 2].freq) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        FreqItem x = items[curr];
        while (curr * 2 <= size) {
            int smallest = curr * 2;
            if (smallest + 1 <= size && items[smallest + 1].freq < items[smallest].freq) {
                smallest++;
            }
            if (items[smallest].freq < x.freq) {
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
        size = 0;
    }

    bool insert(FreqItem item) {
        if (size < MAX - 1) {
            items[++size] = item;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    FreqItem extractMin() {
        FreqItem top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return size == 0;
    }
};

void topKFrequent(int nums[], int n, int k, int out[], int& outCount) {
    FreqItem table[MAX];
    int uniqueCount = 0;

    for (int i = 0; i < n; i++) {
        int found = -1;
        for (int j = 0; j < uniqueCount; j++) {
            if (table[j].val == nums[i]) {
                found = j;
                break;
            }
        }
        if (found != -1) {
            table[found].freq++;
        } else {
            table[uniqueCount++] = {nums[i], 1};
        }
    }

    MinHeap heap;
    for (int i = 0; i < uniqueCount; i++) {
        heap.insert(table[i]);
        if (heap.getSize() > k) {
            heap.extractMin();
        }
    }

    outCount = 0;
    while (!heap.isEmpty()) {
        out[outCount++] = heap.extractMin().val;
    }
}

int main() {
    int nums[] = {1, 1, 1, 2, 2, 3};
    int ans[MAX];
    int ansCount = 0;

    topKFrequent(nums, 6, 2, ans, ansCount);

    cout << "Top 2 frequent: [";
    for (int i = 0; i < ansCount; i++) {
        cout << ans[i];
        if (i + 1 < ansCount) cout << ", ";
    }
    cout << "]\n";

    return 0;
}
