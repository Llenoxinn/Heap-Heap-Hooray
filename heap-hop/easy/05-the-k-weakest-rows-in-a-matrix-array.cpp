#include <iostream>
#define MAX 100
using namespace std;

struct RowInfo {
    int soldiers;
    int rowIdx;
};

bool isStronger(RowInfo a, RowInfo b) {
    if (a.soldiers != b.soldiers) return a.soldiers > b.soldiers;
    return a.rowIdx > b.rowIdx;
}

class MaxHeap {
private:
    RowInfo items[MAX];
    int size;

    void heapifyUp(int curr) {
        RowInfo x = items[curr];
        while (curr / 2 > 0 && isStronger(x, items[curr / 2])) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void maxHeapify(int curr) {
        RowInfo x = items[curr];
        while (curr * 2 <= size) {
            int largest = curr * 2;
            if (largest + 1 <= size && isStronger(items[largest + 1], items[largest])) {
                largest++;
            }
            if (isStronger(items[largest], x)) {
                items[curr] = items[largest];
                curr = largest;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MaxHeap() {
        size = 0;
    }

    bool insert(RowInfo r) {
        if (size < MAX - 1) {
            items[++size] = r;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    RowInfo extractMax() {
        RowInfo top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return top;
    }

    int getSize() {
        return size;
    }
};

int countSoldiers(int row[], int cols) {
    int lo = 0;
    int hi = cols;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (row[mid] == 1) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

void kWeakestRows(int mat[][5], int rows, int cols, int k, int res[]) {
    MaxHeap heap;
    for (int i = 0; i < rows; i++) {
        heap.insert({countSoldiers(mat[i], cols), i});
        if (heap.getSize() > k) {
            heap.extractMax();
        }
    }

    for (int i = k - 1; i >= 0; i--) {
        res[i] = heap.extractMax().rowIdx;
    }
}

int main() {
    int mat[5][5] = {
        {1, 1, 0, 0, 0},
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {1, 1, 1, 1, 1}
    };
    int ans[MAX];
    kWeakestRows(mat, 5, 5, 3, ans);

    cout << "3 weakest rows: [";
    for (int i = 0; i < 3; i++) {
        cout << ans[i];
        if (i + 1 < 3) cout << ", ";
    }
    cout << "]\n";
    return 0;
}
