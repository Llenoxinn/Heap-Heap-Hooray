#include <iostream>
#define MAX 20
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

public:
    MinHeap() {
        size = 0;
    }

    // O(n) worst-case time, O(1) auxiliary space; rejects duplicates
    bool insertNoDuplicates(int x) {
        if (size >= MAX - 1) {
            return false;
        }

        // Fast-fail: if x < root (minimum), x cannot exist anywhere in the Min-Heap
        if (size > 0 && x >= items[1]) {
            for (int i = 1; i <= size; i++) {
                if (items[i] == x) {
                    return false;
                }
            }
        }

        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    int getSize() {
        return size;
    }

    void display() {
        cout << "size=" << size << " : [";
        for (int i = 1; i <= size; i++) {
            cout << items[i];
            if (i < size) cout << ", ";
        }
        cout << "]\n";
    }
};

int main() {
    MinHeap h;
    int inputs[] = {20, 10, 30, 20, 5, 10, 15, 5};
    for (int i = 0; i < 8; i++) {
        bool ok = h.insertNoDuplicates(inputs[i]);
        cout << "insertNoDuplicates(" << inputs[i] << ") -> "
             << (ok ? "true " : "false") << " | ";
        h.display();
    }
    return 0;
}
