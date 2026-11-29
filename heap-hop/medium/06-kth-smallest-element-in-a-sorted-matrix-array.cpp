#include <iostream>
#define MAX 100
using namespace std;

struct Cell {
    int val;
    int row;
    int col;
};

class MinHeap {
private:
    Cell items[MAX];
    int size;

    void heapifyUp(int curr) {
        Cell x = items[curr];
        while (curr / 2 > 0 && x.val < items[curr / 2].val) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        Cell x = items[curr];
        while (curr * 2 <= size) {
            int smallest = curr * 2;
            if (smallest + 1 <= size && items[smallest + 1].val < items[smallest].val) {
                smallest++;
            }
            if (items[smallest].val < x.val) {
                items[curr] = items[smallest];
                curr = smallest;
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

    bool insert(Cell c) {
        if (size < MAX - 1) {
            items[++size] = c;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    Cell extractMin() {
        Cell top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }
};

int kthSmallest(int matrix[][3], int n, int k) {
    MinHeap heap;
    int rowsToSeed = n < k ? n : k;
    for (int r = 0; r < rowsToSeed; r++) {
        heap.insert({matrix[r][0], r, 0});
    }

    int ans = 0;
    for (int step = 0; step < k; step++) {
        Cell cur = heap.extractMin();
        ans = cur.val;
        if (cur.col + 1 < n) {
            heap.insert({matrix[cur.row][cur.col + 1], cur.row, cur.col + 1});
        }
    }
    return ans;
}

int main() {
    int mat[3][3] = {
        {1, 5, 9},
        {10, 11, 13},
        {12, 13, 15}
    };
    cout << "Test 1 (k=8) -> " << kthSmallest(mat, 3, 8) << "\n";
    cout << "Test 2 (k=4) -> " << kthSmallest(mat, 3, 4) << "\n";
    return 0;
}
