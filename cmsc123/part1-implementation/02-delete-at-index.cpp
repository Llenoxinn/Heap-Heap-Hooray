#include <iostream>
#define MAX 20
using namespace std;

class MinHeap {
private:
    int items[MAX];
    int size;

public:
    MinHeap() {
        size = 0;
    }

    bool insert(int x) {
        if (size >= MAX - 1) return false;
        int curr = ++size;
        while (curr / 2 > 0 && x < items[curr / 2]) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
        return true;
    }

    // O(log n) time, O(1) space; does NOT call remove(), extractMin(), or decreaseKey()
    bool deleteAt(int index) {
        if (index < 1 || index > size) {
            return false;
        }

        items[index] = items[size];
        size--;

        if (index > size) {
            return true; // Deleted the last element
        }

        // Case 1: replacement is smaller than its new parent -> percolate UP
        if (index > 1 && items[index] < items[index / 2]) {
            int curr = index;
            int x = items[curr];
            while (curr / 2 > 0 && x < items[curr / 2]) {
                items[curr] = items[curr / 2];
                curr = curr / 2;
            }
            items[curr] = x;
        } else {
            // Case 2: replacement may be larger than children -> percolate DOWN
            int curr = index;
            int x = items[curr];
            while (curr * 2 <= size) {
                int s = curr * 2;
                if (s + 1 <= size && items[s + 1] < items[s]) {
                    s++;
                }
                if (items[s] < x) {
                    items[curr] = items[s];
                    curr = s;
                } else {
                    break;
                }
            }
            items[curr] = x;
        }

        return true;
    }

    bool isValidMinHeap() {
        for (int i = 1; i <= size / 2; i++) {
            int l = 2 * i;
            int r = 2 * i + 1;
            if (l <= size && items[i] > items[l]) return false;
            if (r <= size && items[i] > items[r]) return false;
        }
        return true;
    }

    void display() {
        cout << "[";
        for (int i = 1; i <= size; i++) {
            cout << items[i];
            if (i < size) cout << ", ";
        }
        cout << "] (valid=" << (isValidMinHeap() ? "true" : "false") << ")\n";
    }
};

int main() {
    MinHeap h;
    // Build [1, 50, 2, 60, 70, 3, 4]
    int vals[] = {1, 50, 2, 60, 70, 3, 4};
    for (int i = 0; i < 7; i++) h.insert(vals[i]);

    cout << "Initial:       ";
    h.display();

    // Forces percolate UP (4 replaces 60 under parent 50!)
    h.deleteAt(4);
    cout << "deleteAt(4):   ";
    h.display();

    // Forces percolate DOWN (root deleted)
    h.deleteAt(1);
    cout << "deleteAt(1):   ";
    h.display();

    // Delete last element
    h.deleteAt(5);
    cout << "deleteAt(5):   ";
    h.display();

    cout << "deleteAt(99):  " << (h.deleteAt(99) ? "true" : "false") << "\n";
    return 0;
}
