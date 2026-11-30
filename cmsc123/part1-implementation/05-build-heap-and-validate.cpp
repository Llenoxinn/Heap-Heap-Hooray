#include <iostream>
#define MAX 50
using namespace std;

class MinHeap {
private:
    int items[MAX];
    int size;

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

    // O(n) Floyd's bottom-up buildHeap without calling insert()
    void buildHeap(int arr[], int n) {
        if (n > MAX - 1) n = MAX - 1;
        size = n;
        for (int i = 0; i < n; i++) {
            items[i + 1] = arr[i];
        }
        for (int i = size / 2; i >= 1; i--) {
            minHeapify(i);
        }
    }

    // O(n) time, O(1) space validation
    bool isValidMinHeap() {
        for (int i = 1; i <= size / 2; i++) {
            int left = 2 * i;
            int right = 2 * i + 1;
            if (left <= size && items[i] > items[left]) {
                return false;
            }
            if (right <= size && items[i] > items[right]) {
                return false;
            }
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
    int arr[] = {40, 20, 30, 10, 50, 5, 15};
    h.buildHeap(arr, 7);
    cout << "After O(n) buildHeap: ";
    h.display();

    int evenArr[] = {9, 8, 7, 6, 5, 4};
    h.buildHeap(evenArr, 6);
    cout << "After even-size buildHeap: ";
    h.display();

    return 0;
}
