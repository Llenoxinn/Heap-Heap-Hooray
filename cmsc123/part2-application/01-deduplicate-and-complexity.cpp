#include <iostream>
#define MAX 50
using namespace std;

// --- Black-Box MinHeap ADT (Given on Exam) ---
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

// --- Part 2 Application: Uses ONLY Public MinHeap ADT Operations ---
void removeDuplicates(MinHeap& h) {
    MinHeap temp;
    bool hasLast = false;
    int lastInserted = 0;

    while (!h.isEmpty()) {
        int val = h.extractMin();
        if (!hasLast || val != lastInserted) {
            temp.insert(val);
            lastInserted = val;
            hasLast = true;
        }
    }

    while (!temp.isEmpty()) {
        h.insert(temp.extractMin());
    }
}

int main() {
    MinHeap h;
    int data[] = {5, 2, 5, 1, 2, 8, 1, 8};
    for (int i = 0; i < 8; i++) h.insert(data[i]);

    cout << "Before removeDuplicates, size = " << h.getSize() << "\n";
    removeDuplicates(h);
    cout << "After removeDuplicates,  size = " << h.getSize() << "\n";

    cout << "Draining unique elements: ";
    while (!h.isEmpty()) {
        cout << h.extractMin() << " ";
    }
    cout << "\n";
    return 0;
}
