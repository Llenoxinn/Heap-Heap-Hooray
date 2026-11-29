#include <iostream>
#include <vector>
using namespace std;

struct PointItem {
    int x;
    int y;
    long long distSq;
};

class MaxHeap {
private:
    vector<PointItem> items;
    int size;

    void heapifyUp(int curr) {
        PointItem p = items[curr];
        while (curr / 2 > 0 && p.distSq > items[curr / 2].distSq) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = p;
    }

    void maxHeapify(int curr) {
        PointItem p = items[curr];
        while (curr * 2 <= size) {
            int largest = curr * 2;
            if (largest + 1 <= size && items[largest + 1].distSq > items[largest].distSq) {
                largest++;
            }
            if (items[largest].distSq > p.distSq) {
                items[curr] = items[largest];
                curr = largest;
            } else {
                break;
            }
        }
        items[curr] = p;
    }

public:
    MaxHeap() {
        items.push_back({0, 0, 0});
        size = 0;
    }

    void insert(PointItem p) {
        if (size + 1 < (int)items.size()) {
            items[++size] = p;
        } else {
            items.push_back(p);
            size++;
        }
        heapifyUp(size);
    }

    PointItem extractMax() {
        PointItem top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return top;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return size == 0;
    }
};

vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
    MaxHeap heap;
    for (int i = 0; i < (int)points.size(); i++) {
        long long x = points[i][0];
        long long y = points[i][1];
        heap.insert({points[i][0], points[i][1], x * x + y * y});
        if (heap.getSize() > k) {
            heap.extractMax();
        }
    }

    vector<vector<int>> ans;
    while (!heap.isEmpty()) {
        PointItem p = heap.extractMax();
        ans.push_back({p.x, p.y});
    }
    return ans;
}

int main() {
    vector<vector<int>> pts = {{3, 3}, {5, -1}, {-2, 4}};
    vector<vector<int>> ans = kClosest(pts, 2);

    cout << "2 closest points: [";
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << "[" << ans[i][0] << ", " << ans[i][1] << "]";
        if (i + 1 < (int)ans.size()) cout << ", ";
    }
    cout << "]\n";

    return 0;
}
