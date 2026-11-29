#include <iostream>
#include <unordered_map>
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

    bool isEmpty() {
        return size == 0;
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

    bool isEmpty() {
        return size == 0;
    }
};

class DualHeapWindow {
private:
    MaxHeap lower;
    MinHeap upper;
    unordered_map<int, int> delayed;
    int lowerSize;
    int upperSize;
    int k;

    void pruneLower() {
        while (!lower.isEmpty() && delayed[lower.getMax()] > 0) {
            int val = lower.extractMax();
            delayed[val]--;
        }
    }

    void pruneUpper() {
        while (!upper.isEmpty() && delayed[upper.getMin()] > 0) {
            int val = upper.extractMin();
            delayed[val]--;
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
        delayed[num]++;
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

vector<double> medianSlidingWindow(vector<int>& nums, int k) {
    DualHeapWindow win(k);
    vector<double> res;

    for (int i = 0; i < (int)nums.size(); i++) {
        win.addNum(nums[i]);
        if (i >= k) {
            win.removeNum(nums[i - k]);
        }
        if (i >= k - 1) {
            res.push_back(win.getMedian());
        }
    }
    return res;
}

int main() {
    vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    vector<double> ans = medianSlidingWindow(nums, 3);

    cout << "Window medians (k=3): [";
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << ans[i];
        if (i + 1 < (int)ans.size()) cout << ", ";
    }
    cout << "]\n";
    return 0;
}
