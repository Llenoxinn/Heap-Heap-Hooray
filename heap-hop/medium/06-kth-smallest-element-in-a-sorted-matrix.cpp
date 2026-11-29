#include <iostream>
#include <vector>
using namespace std;

struct Cell {
    int val;
    int row;
    int col;
};

class MinHeap {
private:
    vector<Cell> items;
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
        items.push_back({0, -1, -1});
        size = 0;
    }

    void insert(Cell c) {
        if (size + 1 < (int)items.size()) {
            items[++size] = c;
        } else {
            items.push_back(c);
            size++;
        }
        heapifyUp(size);
    }

    Cell extractMin() {
        Cell top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }
};

int kthSmallest(vector<vector<int>>& matrix, int k) {
    int n = (int)matrix.size();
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
    vector<vector<int>> mat = {
        {1, 5, 9},
        {10, 11, 13},
        {12, 13, 15}
    };
    cout << "Test 1 (k=8) -> " << kthSmallest(mat, 8) << "\n";
    cout << "Test 2 (k=4) -> " << kthSmallest(mat, 4) << "\n";
    return 0;
}
