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
    int getMin() { return size == 0 ? -1 : items[1]; }
    int extractMin() {
        if (size == 0) return -1;
        int m = items[1];
        items[1] = items[size--];
        if (size > 0) minHeapify(1);
        return m;
    }
    bool isEmpty() { return size == 0; }
    int getSize() { return size; }
};

// --- Part 2 Application: Pure ADT, Non-Destructive ---
int kthSmallestPreserve(MinHeap& h, int k) {
    if (k < 1 || k > h.getSize()) {
        return -1;
    }
    if (k == 1) {
        return h.getMin();
    }

    MinHeap backup;
    int ans = -1;
    for (int i = 1; i <= k; i++) {
        int val = h.extractMin();
        backup.insert(val);
        if (i == k) {
            ans = val;
        }
    }

    // Restore original heap contents
    while (!backup.isEmpty()) {
        h.insert(backup.extractMin());
    }

    return ans;
}

int main() {
    MinHeap h;
    int data[] = {12, 3, 7, 19, 5};
    for (int i = 0; i < 5; i++) h.insert(data[i]);

    cout << "1st smallest: " << kthSmallestPreserve(h, 1) << " (size=" << h.getSize() << ")\n";
    cout << "3rd smallest: " << kthSmallestPreserve(h, 3) << " (size=" << h.getSize() << ")\n";
    cout << "5th smallest: " << kthSmallestPreserve(h, 5) << " (size=" << h.getSize() << ")\n";

    cout << "Verify all elements intact: ";
    while (!h.isEmpty()) cout << h.extractMin() << " ";
    cout << "\n";
    return 0;
}
