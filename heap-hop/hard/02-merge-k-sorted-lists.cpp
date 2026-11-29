#include <iostream>
#include <vector>
using namespace std;

struct FrontierNode {
    int val;
    int listIdx;
    int elemIdx;
};

class MinHeap {
private:
    vector<FrontierNode> items;
    int size;

    void heapifyUp(int curr) {
        FrontierNode x = items[curr];
        while (curr / 2 > 0 && x.val < items[curr / 2].val) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        FrontierNode x = items[curr];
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

    void insert(FrontierNode node) {
        if (size + 1 < (int)items.size()) {
            items[++size] = node;
        } else {
            items.push_back(node);
            size++;
        }
        heapifyUp(size);
    }

    FrontierNode extractMin() {
        FrontierNode top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }

    bool isEmpty() {
        return size == 0;
    }
};

vector<int> mergeKLists(vector<vector<int>>& lists) {
    MinHeap heap;
    for (int i = 0; i < (int)lists.size(); i++) {
        if (!lists[i].empty()) {
            heap.insert({lists[i][0], i, 0});
        }
    }

    vector<int> merged;
    while (!heap.isEmpty()) {
        FrontierNode cur = heap.extractMin();
        merged.push_back(cur.val);
        int nextIdx = cur.elemIdx + 1;
        if (nextIdx < (int)lists[cur.listIdx].size()) {
            heap.insert({lists[cur.listIdx][nextIdx], cur.listIdx, nextIdx});
        }
    }
    return merged;
}

int main() {
    vector<vector<int>> lists = {
        {1, 4, 5},
        {1, 3, 4},
        {2, 6}
    };

    vector<int> merged = mergeKLists(lists);
    cout << "Merged: [";
    for (int i = 0; i < (int)merged.size(); i++) {
        cout << merged[i];
        if (i + 1 < (int)merged.size()) cout << ", ";
    }
    cout << "]\n";

    return 0;
}
