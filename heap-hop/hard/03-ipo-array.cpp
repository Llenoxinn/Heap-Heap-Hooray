#include <iostream>
#define MAX 200
using namespace std;

struct Project {
    int capital;
    int profit;
};

class CapitalMinHeap {
private:
    Project items[MAX];
    int size;

    void heapifyUp(int curr) {
        Project x = items[curr];
        while (curr / 2 > 0 && x.capital < items[curr / 2].capital) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        Project x = items[curr];
        while (curr * 2 <= size) {
            int smallest = curr * 2;
            if (smallest + 1 <= size && items[smallest + 1].capital < items[smallest].capital) {
                smallest++;
            }
            if (items[smallest].capital < x.capital) {
                items[curr] = items[smallest];
                curr = smallest;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    CapitalMinHeap() {
        size = 0;
    }

    bool insert(Project p) {
        if (size < MAX - 1) {
            items[++size] = p;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    Project getMin() {
        return items[1];
    }

    Project extractMin() {
        Project top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }

    bool isEmpty() {
        return size == 0;
    }
};

class ProfitMaxHeap {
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
    ProfitMaxHeap() {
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

int findMaximizedCapital(int k, int w, int profits[], int capital[], int n) {
    CapitalMinHeap locked;
    ProfitMaxHeap available;

    for (int i = 0; i < n; i++) {
        locked.insert({capital[i], profits[i]});
    }

    for (int step = 0; step < k; step++) {
        while (!locked.isEmpty() && locked.getMin().capital <= w) {
            available.insert(locked.extractMin().profit);
        }
        if (available.isEmpty()) break;
        w += available.extractMax();
    }

    return w;
}

int main() {
    int p1[] = {1, 2, 3};
    int c1[] = {0, 1, 1};
    cout << "Test 1 (k=2, w=0) -> " << findMaximizedCapital(2, 0, p1, c1, 3) << "\n";

    int p2[] = {1, 2, 3};
    int c2[] = {0, 1, 2};
    cout << "Test 2 (k=3, w=0) -> " << findMaximizedCapital(3, 0, p2, c2, 3) << "\n";

    return 0;
}
