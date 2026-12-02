#include <iostream>
#define MAX 16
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
        size = 0;
    }

    bool insert(int x) {
        if (size >= MAX - 1) {
            return false;
        }
        items[++size] = x;
        heapifyUp(size);
        return true;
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

// Approach 1: Raw-Array Greedy Max-Heap Simulation — O(sum) time, O(1) space
int fillCupsHeap(int amount[], int n) {
    MaxHeap heap;
    for (int i = 0; i < n; i++) {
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
int fillCupsOptimal(int amount[], int n) {
    long long total = 0;
    int maxVal = 0;
    for (int i = 0; i < n; i++) {
        total += amount[i];
        if (amount[i] > maxVal) {
            maxVal = amount[i];
        }
    }
    long long halfCeil = (total + 1) / 2;
    return (int)(maxVal > halfCeil ? maxVal : halfCeil);
}

int verifyCase(int amount[], int n, int expected) {
    int ansHeap = fillCupsHeap(amount, n);
    int ansOpt = fillCupsOptimal(amount, n);
    cout << "Heap: " << ansHeap << ", Optimal: " << ansOpt
         << " (Expected: " << expected << ")\n";
    return (ansHeap == expected && ansOpt == expected) ? 0 : 1;
}

int main() {
    int failures = 0;

    int t1[] = {1, 4, 2};
    cout << "Test 1 (LC Example 1) -> ";
    failures += verifyCase(t1, 3, 4);

    int t2[] = {5, 4, 4};
    cout << "Test 2 (LC Example 2) -> ";
    failures += verifyCase(t2, 3, 7);

    int t3[] = {5, 0, 0};
    cout << "Test 3 (Single Type) -> ";
    failures += verifyCase(t3, 3, 5);

    int t4[] = {0, 0, 0};
    cout << "Test 4 (All Zero) -> ";
    failures += verifyCase(t4, 3, 0);

    int t5[] = {3, 3, 3};
    cout << "Test 5 (Balanced Triple) -> ";
    failures += verifyCase(t5, 3, 5);

    return failures == 0 ? 0 : 1;
}
