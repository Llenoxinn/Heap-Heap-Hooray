#include <iostream>
#include <vector>
using namespace std;

struct PairNode {
    int sum;
    int i;
    int j;
};

class MinHeap {
private:
    vector<PairNode> items;
    int size;

    void heapifyUp(int curr) {
        PairNode x = items[curr];
        while (curr / 2 > 0 && x.sum < items[curr / 2].sum) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        PairNode x = items[curr];
        while (curr * 2 <= size) {
            int smallest = curr * 2;
            if (smallest + 1 <= size && items[smallest + 1].sum < items[smallest].sum) {
                smallest++;
            }
            if (items[smallest].sum < x.sum) {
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

    void insert(PairNode node) {
        if (size + 1 < (int)items.size()) {
            items[++size] = node;
        } else {
            items.push_back(node);
            size++;
        }
        heapifyUp(size);
    }

    PairNode extractMin() {
        PairNode top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }

    bool isEmpty() {
        return size == 0;
    }
};

vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
    vector<vector<int>> ans;
    int n1 = (int)nums1.size();
    int n2 = (int)nums2.size();
    if (n1 == 0 || n2 == 0 || k == 0) return ans;

    MinHeap heap;
    int limit = n1 < k ? n1 : k;
    for (int i = 0; i < limit; i++) {
        heap.insert({nums1[i] + nums2[0], i, 0});
    }

    while (!heap.isEmpty() && (int)ans.size() < k) {
        PairNode cur = heap.extractMin();
        ans.push_back({nums1[cur.i], nums2[cur.j]});
        if (cur.j + 1 < n2) {
            heap.insert({nums1[cur.i] + nums2[cur.j + 1], cur.i, cur.j + 1});
        }
    }
    return ans;
}

int main() {
    vector<int> a = {1, 7, 11};
    vector<int> b = {2, 4, 6};
    vector<vector<int>> ans = kSmallestPairs(a, b, 3);

    cout << "3 smallest pairs: [";
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << "[" << ans[i][0] << ", " << ans[i][1] << "]";
        if (i + 1 < (int)ans.size()) cout << ", ";
    }
    cout << "]\n";
    return 0;
}
