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

public:
    MinHeap() {
        size = 0;
    }

    bool insert(int x) {
        if (size >= MAX - 1) return false;
        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    // O(log n) bidirectional key update
    bool changeKey(int i, int newVal) {
        if (i < 1 || i > size) return false;
        int oldVal = items[i];
        items[i] = newVal;
        if (newVal < oldVal) {
            heapifyUp(i);
        } else if (newVal > oldVal) {
            minHeapify(i);
        }
        return true;
    }

    // O(n + m) merge via concatenate + Floyd's bottom-up heapify
    bool mergeHeaps(MinHeap& other) {
        if (size + other.size >= MAX) return false;
        for (int j = 1; j <= other.size; j++) {
            items[++size] = other.items[j];
        }
        for (int i = size / 2; i >= 1; i--) {
            minHeapify(i);
        }
        return true;
    }

    bool isValidMinHeap() {
        for (int i = 1; i <= size / 2; i++) {
            if (2 * i <= size && items[i] > items[2 * i]) return false;
            if (2 * i + 1 <= size && items[i] > items[2 * i + 1]) return false;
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
    MinHeap h1;
    int a[] = {5, 10, 15, 20, 50};
    for (int i = 0; i < 5; i++) h1.insert(a[i]);

    cout << "Initial h1:         ";
    h1.display();

    h1.changeKey(4, 2);
    cout << "changeKey(4, 2):    ";
    h1.display();

    h1.changeKey(1, 30);
    cout << "changeKey(1, 30):   ";
    h1.display();

    MinHeap h2;
    int b[] = {2, 8, 12};
    for (int i = 0; i < 3; i++) h2.insert(b[i]);

    h1.mergeHeaps(h2);
    cout << "After mergeHeaps:   ";
    h1.display();

    return 0;
}
