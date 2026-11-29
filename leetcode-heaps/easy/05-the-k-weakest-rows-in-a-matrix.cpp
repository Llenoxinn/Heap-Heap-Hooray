#include <iostream>
#include <vector>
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
    vector<RowInfo> items;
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
        items.push_back({0, -1});
        size = 0;
    }

    void insert(RowInfo r) {
        if (size + 1 < (int)items.size()) {
            items[++size] = r;
        } else {
            items.push_back(r);
            size++;
        }
        heapifyUp(size);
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

int countSoldiers(vector<int>& row) {
    int lo = 0;
    int hi = (int)row.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (row[mid] == 1) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

vector<int> kWeakestRows(vector<vector<int>>& mat, int k) {
    MaxHeap heap;
    for (int i = 0; i < (int)mat.size(); i++) {
        heap.insert({countSoldiers(mat[i]), i});
        if (heap.getSize() > k) {
            heap.extractMax();
        }
    }

    vector<int> res(k);
    for (int i = k - 1; i >= 0; i--) {
        res[i] = heap.extractMax().rowIdx;
    }
    return res;
}

int main() {
    vector<vector<int>> mat = {
        {1, 1, 0, 0, 0},
        {1, 1, 1, 1, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {1, 1, 1, 1, 1}
    };
    vector<int> ans = kWeakestRows(mat, 3);
    cout << "3 weakest rows: [";
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << ans[i];
        if (i + 1 < (int)ans.size()) cout << ", ";
    }
    cout << "]\n";
    return 0;
}
