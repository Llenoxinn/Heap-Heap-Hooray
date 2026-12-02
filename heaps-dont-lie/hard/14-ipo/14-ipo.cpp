#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Project {
    int cap;
    int profit;
};

class CapitalMinHeap {
private:
    vector<Project> items;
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
        items.push_back({0, 0}); // 1-indexed sentinel
        size = 0;
    }

    void insert(Project p) {
        size++;
        if (size < (int)items.size()) {
            items[size] = p;
        } else {
            items.push_back(p);
        }
        heapifyUp(size);
    }

    Project getMin() {
        if (size == 0) return {0, 0};
        return items[1];
    }

    Project extractMin() {
        if (size == 0) return {0, 0};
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
    ProfitMaxHeap() {
        items.push_back(0);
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

void mergeProjects(vector<Project>& arr, vector<Project>& tmp, int lo, int mid, int hi) {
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

void mergeSortProjects(vector<Project>& arr, vector<Project>& tmp, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    mergeSortProjects(arr, tmp, lo, mid);
    mergeSortProjects(arr, tmp, mid + 1, hi);
    mergeProjects(arr, tmp, lo, mid, hi);
}

// Approach 1: Dual-Heap Greedy (CapitalMinHeap + ProfitMaxHeap) — O((n + k) log n)
long long findMaximizedCapitalDualHeap(int k, int w, vector<int> profits, vector<int> capital) {
    int n = (int)profits.size();
    CapitalMinHeap locked;
    for (int i = 0; i < n; i++) {
        locked.insert({capital[i], profits[i]});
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
long long findMaximizedCapitalSorted(int k, int w, vector<int> profits, vector<int> capital) {
    int n = (int)profits.size();
    vector<Project> projects(n);
    for (int i = 0; i < n; i++) {
        projects[i] = {capital[i], profits[i]};
    }

    if (n > 1) {
        vector<Project> tmp(n);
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

int runTest(string label, int k, int w, vector<int> profits, vector<int> capital, long long expected) {
    long long ansDual = findMaximizedCapitalDualHeap(k, w, profits, capital);
    long long ansSort = findMaximizedCapitalSorted(k, w, profits, capital);

    cout << label << " -> DualHeap: " << ansDual << ", Sort+MaxHeap: " << ansSort
         << " (Expected: " << expected << ")\n";

    if (ansDual != expected || ansSort != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", 2, 0, {1, 2, 3}, {0, 1, 1}, 4);
    failures += runTest("Test 2 (LC Example 2)", 3, 0, {1, 2, 3}, {0, 1, 2}, 6);
    failures += runTest("Test 3 (Unaffordable Capital)", 2, 0, {5, 10}, {1, 2}, 0);
    failures += runTest("Test 4 (k > n)", 5, 1, {2, 3, 5}, {0, 1, 3}, 11);

    return failures == 0 ? 0 : 1;
}
