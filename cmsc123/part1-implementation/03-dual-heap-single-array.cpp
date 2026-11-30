#include <iostream>
#define MAX 10
using namespace std;

class DualHeap {
private:
    int items[MAX];
    int size1; // Heap 1 (Min-Heap): logical 1..size1 -> physical 0..size1-1
    int size2; // Heap 2 (Max-Heap): logical 1..size2 -> physical MAX-1 down to MAX-size2

    int pos1(int logical) { return logical - 1; }
    int pos2(int logical) { return MAX - logical; }

    void heapifyUp1(int curr) {
        int x = items[pos1(curr)];
        while (curr / 2 > 0 && x < items[pos1(curr / 2)]) {
            items[pos1(curr)] = items[pos1(curr / 2)];
            curr = curr / 2;
        }
        items[pos1(curr)] = x;
    }

    void heapifyDown1(int curr) {
        int x = items[pos1(curr)];
        while (curr * 2 <= size1) {
            int s = curr * 2;
            if (s + 1 <= size1 && items[pos1(s + 1)] < items[pos1(s)]) {
                s++;
            }
            if (items[pos1(s)] < x) {
                items[pos1(curr)] = items[pos1(s)];
                curr = s;
            } else {
                break;
            }
        }
        items[pos1(curr)] = x;
    }

    void heapifyUp2(int curr) {
        int x = items[pos2(curr)];
        while (curr / 2 > 0 && x > items[pos2(curr / 2)]) {
            items[pos2(curr)] = items[pos2(curr / 2)];
            curr = curr / 2;
        }
        items[pos2(curr)] = x;
    }

    void heapifyDown2(int curr) {
        int x = items[pos2(curr)];
        while (curr * 2 <= size2) {
            int l = curr * 2;
            if (l + 1 <= size2 && items[pos2(l + 1)] > items[pos2(l)]) {
                l++;
            }
            if (items[pos2(l)] > x) {
                items[pos2(curr)] = items[pos2(l)];
                curr = l;
            } else {
                break;
            }
        }
        items[pos2(curr)] = x;
    }

public:
    DualHeap() {
        size1 = 0;
        size2 = 0;
    }

    bool insert(int heapIndex, int data) {
        if (size1 + size2 >= MAX) {
            return false; // Shared array is full
        }
        if (heapIndex == 1) {
            items[pos1(++size1)] = data;
            heapifyUp1(size1);
            return true;
        }
        if (heapIndex == 2) {
            items[pos2(++size2)] = data;
            heapifyUp2(size2);
            return true;
        }
        return false;
    }

    int extract(int heapIndex) {
        if (heapIndex == 1) {
            if (size1 == 0) return -1;
            int minVal = items[pos1(1)];
            items[pos1(1)] = items[pos1(size1)];
            size1--;
            if (size1 > 0) heapifyDown1(1);
            return minVal;
        }
        if (heapIndex == 2) {
            if (size2 == 0) return -1;
            int maxVal = items[pos2(1)];
            items[pos2(1)] = items[pos2(size2)];
            size2--;
            if (size2 > 0) heapifyDown2(1);
            return maxVal;
        }
        return -1;
    }

    int getSize(int heapIndex) {
        if (heapIndex == 1) return size1;
        if (heapIndex == 2) return size2;
        return 0;
    }
};

int main() {
    DualHeap dh;
    dh.insert(1, 30);
    dh.insert(1, 10);
    dh.insert(1, 20);
    dh.insert(1, 5);

    dh.insert(2, 15);
    dh.insert(2, 99);
    dh.insert(2, 42);
    dh.insert(2, 7);

    cout << "Draining Heap 1 (Min-Heap): ";
    while (dh.getSize(1) > 0) cout << dh.extract(1) << " ";
    cout << "\n";

    cout << "Draining Heap 2 (Max-Heap): ";
    while (dh.getSize(2) > 0) cout << dh.extract(2) << " ";
    cout << "\n";

    return 0;
}
