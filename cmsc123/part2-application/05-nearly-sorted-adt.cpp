#include <iostream>
#define MAX 50
using namespace std;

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
            int s = curr * 2;
            if (s + 1 <= size && items[s + 1] < items[s]) s++;
            if (items[s] < x) {
                items[curr] = items[s];
                curr = s;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MinHeap() { size = 0; }
    bool insert(int x) {
        if (size >= MAX - 1) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
    }
    int extractMin() {
        if (size == 0) return -1;
        int m = items[1];
        items[1] = items[size--];
        if (size > 0) minHeapify(1);
        return m;
    }
    bool isEmpty() { return size == 0; }
};

// --- Part 2 Application: O(n log k) Using ONLY MinHeap ADT ---
void sortKSorted(int arr[], int n, int k) {
    MinHeap h;
    int initial = (k + 1 < n) ? (k + 1) : n;

    for (int i = 0; i < initial; i++) {
        h.insert(arr[i]);
    }

    int out = 0;
    for (int i = initial; i < n; i++) {
        arr[out++] = h.extractMin();
        h.insert(arr[i]);
    }

    while (!h.isEmpty()) {
        arr[out++] = h.extractMin();
    }
}

int main() {
    int arr[] = {6, 5, 3, 2, 8, 10, 9};
    int n = 7;
    sortKSorted(arr, n, 3);

    cout << "Sorted (k=3): [";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i + 1 < n) cout << ", ";
    }
    cout << "]\n";
    return 0;
}
