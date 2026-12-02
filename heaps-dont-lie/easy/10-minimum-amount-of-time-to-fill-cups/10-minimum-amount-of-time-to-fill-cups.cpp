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
            int child = curr * 2;
            if (child + 1 <= size && items[child + 1] > items[child]) {
                child++;
            }
            if (items[child] > x) {
                items[curr] = items[child];
                curr = child;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MaxHeap() {
        items.push_back(0); // 1-indexed sentinel
        size = 0;
    }

    void insert(int x) {
        size++;
        if (size < (int)items.size()) {
            items[size] = x;
        } else {
            items.push_back(x);
        }
        heapifyUp(size);
    }

    int extractMax() {
        if (size == 0) {
            return 0;
        }
        int topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) {
            maxHeapify(1);
        }
        return topVal;
    }

    bool isEmpty() {
        return size == 0;
    }
};

// Approach 1: Greedy Max-Heap Pair Reduction — O(sum) time, O(1) space
int fillCupsHeap(vector<int> amount) {
    MaxHeap heap;
    for (int i = 0; i < (int)amount.size(); i++) {
        if (amount[i] > 0) {
            heap.insert(amount[i]);
        }
    }

    int seconds = 0;
    while (!heap.isEmpty()) {
        int first = heap.extractMax() - 1;
        int second = 0;
        if (!heap.isEmpty()) {
            second = heap.extractMax() - 1;
        }
        if (first > 0) {
            heap.insert(first);
        }
        if (second > 0) {
            heap.insert(second);
        }
        seconds++;
    }

    return seconds;
}

// Approach 2: Closed-Form Greedy Lower Bound — O(1) time, O(1) space
int fillCupsOptimal(vector<int> amount) {
    long long total = 0;
    int maxVal = 0;
    for (int i = 0; i < (int)amount.size(); i++) {
        total += amount[i];
        if (amount[i] > maxVal) {
            maxVal = amount[i];
        }
    }
    long long halfCeil = (total + 1) / 2;
    return (int)(maxVal > halfCeil ? maxVal : halfCeil);
}

int runTest(string label, vector<int> amount, int expected) {
    int ansHeap = fillCupsHeap(amount);
    int ansOpt = fillCupsOptimal(amount);

    cout << label << " -> Heap: " << ansHeap << ", Optimal: " << ansOpt
         << " (Expected: " << expected << ")\n";

    if (ansHeap != expected || ansOpt != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", {1, 4, 2}, 4);
    failures += runTest("Test 2 (LC Example 2)", {5, 4, 4}, 7);
    failures += runTest("Test 3 (Single Type)", {5, 0, 0}, 5);
    failures += runTest("Test 4 (All Zero)", {0, 0, 0}, 0);
    failures += runTest("Test 5 (Balanced Triple)", {3, 3, 3}, 5);

    return failures == 0 ? 0 : 1;
}
