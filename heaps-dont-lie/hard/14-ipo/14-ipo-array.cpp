#include <iostream>
#define MAX 1024
using namespace std;

struct Project {
    int cap;
    int profit;
};

class CapitalMinHeap {
private:
    Project items[MAX];
    int size;

    void heapifyUp(int curr) {
        Project x = items[curr];
        while (curr / 2 > 0 && x.cap < items[curr / 2].cap) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        Project x = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && items[child + 1].cap < items[child].cap) {
                child++;
            }
            if (items[child].cap < x.cap) {
                items[curr] = items[child];
                curr = child;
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
        if (size >= MAX - 1) return false;
        items[++size] = p;
        heapifyUp(size);
        return true;
    }

    Project getMin() {
        if (size == 0) {
            Project empty = {0, 0};
            return empty;
        }
        return items[1];
    }

    Project extractMin() {
        if (size == 0) {
            Project empty = {0, 0};
            return empty;
        }
        Project topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return topVal;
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
    ProfitMaxHeap() {
        size = 0;
    }

    bool insert(int x) {
        if (size >= MAX - 1) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    int extractMax() {
        if (size == 0) return 0;
        int topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return topVal;
    }

    bool isEmpty() {
        return size == 0;
    }
};

void mergeProjects(Project arr[], Project tmp[], int lo, int mid, int hi) {
    int i = lo;
    int j = mid + 1;
    int k = lo;
    while (i <= mid && j <= hi) {
        if (arr[i].cap <= arr[j].cap) {
            tmp[k++] = arr[i++];
        } else {
            tmp[k++] = arr[j++];
        }
    }
    while (i <= mid) tmp[k++] = arr[i++];
    while (j <= hi) tmp[k++] = arr[j++];
    for (int idx = lo; idx <= hi; idx++) {
        arr[idx] = tmp[idx];
    }
}

void mergeSortProjects(Project arr[], Project tmp[], int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    mergeSortProjects(arr, tmp, lo, mid);
    mergeSortProjects(arr, tmp, mid + 1, hi);
    mergeProjects(arr, tmp, lo, mid, hi);
}

// Approach 1: Raw-Array Dual-Heap Greedy — O((n + k) log n)
long long findMaximizedCapitalDualHeap(int k, int w, int profits[], int capital[], int n) {
    CapitalMinHeap locked;
    for (int i = 0; i < n; i++) {
        Project p = {capital[i], profits[i]};
        locked.insert(p);
    }

    ProfitMaxHeap available;
    long long currW = w;
    for (int step = 0; step < k; step++) {
        while (!locked.isEmpty() && (long long)locked.getMin().cap <= currW) {
            available.insert(locked.extractMin().profit);
        }
        if (available.isEmpty()) {
            break;
        }
        currW += available.extractMax();
    }

    return currW;
}

// Approach 2 (Fastest Optimal): MergeSort by Capital + Single ProfitMaxHeap — O((n + k) log n)
long long findMaximizedCapitalSorted(int k, int w, int profits[], int capital[], int n) {
    Project projects[MAX];
    Project tmp[MAX];
    for (int i = 0; i < n; i++) {
        projects[i].cap = capital[i];
        projects[i].profit = profits[i];
    }

    if (n > 1) {
        mergeSortProjects(projects, tmp, 0, n - 1);
    }

    ProfitMaxHeap available;
    long long currW = w;
    int idx = 0;
    for (int step = 0; step < k; step++) {
        while (idx < n && (long long)projects[idx].cap <= currW) {
            available.insert(projects[idx].profit);
            idx++;
        }
        if (available.isEmpty()) {
            break;
        }
        currW += available.extractMax();
    }

    return currW;
}

int verifyCase(int k, int w, int profits[], int capital[], int n, long long expected) {
    long long ansDual = findMaximizedCapitalDualHeap(k, w, profits, capital, n);
    long long ansSort = findMaximizedCapitalSorted(k, w, profits, capital, n);
    cout << "DualHeap: " << ansDual << ", Sort+MaxHeap: " << ansSort
         << " (Expected: " << expected << ")\n";
    return (ansDual == expected && ansSort == expected) ? 0 : 1;
}

int main() {
    int failures = 0;

    int p1[] = {1, 2, 3};
    int c1[] = {0, 1, 1};
    cout << "Test 1 (LC Example 1) -> ";
    failures += verifyCase(2, 0, p1, c1, 3, 4);

    int p2[] = {1, 2, 3};
    int c2[] = {0, 1, 2};
    cout << "Test 2 (LC Example 2) -> ";
    failures += verifyCase(3, 0, p2, c2, 3, 6);

    int p3[] = {5, 10};
    int c3[] = {1, 2};
    cout << "Test 3 (Unaffordable Capital) -> ";
    failures += verifyCase(2, 0, p3, c3, 2, 0);

    int p4[] = {2, 3, 5};
    int c4[] = {0, 1, 3};
    cout << "Test 4 (k > n) -> ";
    failures += verifyCase(5, 1, p4, c4, 3, 11);

    return failures == 0 ? 0 : 1;
}
