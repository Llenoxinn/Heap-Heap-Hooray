#include <iostream>
#define MAX 200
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
        size = 0;
    }

    bool insert(int val) {
        if (size < MAX - 1) {
            items[++size] = val;
            heapifyUp(size);
            return true;
        }
        return false;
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

    bool isEmpty() {
        return size == 0;
    }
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
        size = 0;
    }

    bool insert(int val) {
        if (size < MAX - 1) {
            items[++size] = val;
            heapifyUp(size);
            return true;
        }
        return false;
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

    bool isEmpty() {
        return size == 0;
    }
};

class DualHeapWindow {
private:
    MaxHeap lower;
    MinHeap upper;
    int delayedKeys[MAX];
    int delayedCounts[MAX];
    int delayedSize;
    int lowerSize;
    int upperSize;
    int k;

    int findDelayed(int key) {
        for (int i = 0; i < delayedSize; i++) {
            if (delayedKeys[i] == key) return i;
        }
        return -1;
    }

    void incDelayed(int key) {
        int idx = findDelayed(key);
        if (idx != -1) {
            delayedCounts[idx]++;
        } else {
            delayedKeys[delayedSize] = key;
            delayedCounts[delayedSize] = 1;
            delayedSize++;
        }
    }

    int getDelayed(int key) {
        int idx = findDelayed(key);
        return idx != -1 ? delayedCounts[idx] : 0;
    }

    void decDelayed(int key) {
        int idx = findDelayed(key);
        if (idx != -1 && delayedCounts[idx] > 0) {
            delayedCounts[idx]--;
        }
    }

    void pruneLower() {
        while (!lower.isEmpty() && getDelayed(lower.getMax()) > 0) {
            int val = lower.extractMax();
            decDelayed(val);
        }
    }

    void pruneUpper() {
        while (!upper.isEmpty() && getDelayed(upper.getMin()) > 0) {
            int val = upper.extractMin();
            decDelayed(val);
        }
    }

    void rebalance() {
        if (lowerSize > upperSize + 1) {
            upper.insert(lower.extractMax());
            lowerSize--;
            upperSize++;
            pruneLower();
        } else if (lowerSize < upperSize) {
            lower.insert(upper.extractMin());
            upperSize--;
            lowerSize++;
            pruneUpper();
        }
    }

public:
    DualHeapWindow(int windowSize) {
        k = windowSize;
        lowerSize = 0;
        upperSize = 0;
        delayedSize = 0;
    }

    void addNum(int num) {
        if (lowerSize == 0 || num <= lower.getMax()) {
            lower.insert(num);
            lowerSize++;
        } else {
            upper.insert(num);
            upperSize++;
        }
        rebalance();
    }

    void removeNum(int num) {
        incDelayed(num);
        if (num <= lower.getMax()) {
            lowerSize--;
            if (num == lower.getMax()) pruneLower();
        } else {
            upperSize--;
            if (!upper.isEmpty() && num == upper.getMin()) pruneUpper();
        }
        rebalance();
    }

    double getMedian() {
        if (k % 2 == 1) {
            return (double)lower.getMax();
        }
        return ((long long)lower.getMax() + (long long)upper.getMin()) / 2.0;
    }
};

void medianSlidingWindow(int nums[], int n, int k, double out[], int& outCount) {
    DualHeapWindow win(k);
    outCount = 0;

    for (int i = 0; i < n; i++) {
        win.addNum(nums[i]);
        if (i >= k) {
            win.removeNum(nums[i - k]);
        }
        if (i >= k - 1) {
            out[outCount++] = win.getMedian();
        }
    }
}

int main() {
    int nums[] = {1, 3, -1, -3, 5, 3, 6, 7};
    double ans[MAX];
    int ansCount = 0;

    medianSlidingWindow(nums, 8, 3, ans, ansCount);

    cout << "Window medians (k=3): [";
    for (int i = 0; i < ansCount; i++) {
        cout << ans[i];
        if (i + 1 < ansCount) cout << ", ";
    }
    cout << "]\n";
    return 0;
}
