#include <iostream>
#include <vector>
using namespace std;

struct ListNodeItem {
    int val;
    int listIdx;
    int elemIdx;
};

class MinHeap {
private:
    vector<ListNodeItem> items;
    int size;

    void heapifyUp(int curr) {
        ListNodeItem x = items[curr];
        while (curr / 2 > 0 && x.val < items[curr / 2].val) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        ListNodeItem x = items[curr];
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

    void insert(ListNodeItem node) {
        if (size + 1 < (int)items.size()) {
            items[++size] = node;
        } else {
            items.push_back(node);
            size++;
        }
        heapifyUp(size);
    }

    ListNodeItem extractMin() {
        ListNodeItem top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }
};

vector<int> smallestRange(vector<vector<int>>& nums) {
    int k = (int)nums.size();
    MinHeap heap;
    int currMax = nums[0][0];

    for (int i = 0; i < k; i++) {
        heap.insert({nums[i][0], i, 0});
        if (nums[i][0] > currMax) currMax = nums[i][0];
    }

    int bestL = 0;
    int bestR = 0;
    bool hasBest = false;

    while (true) {
        ListNodeItem minNode = heap.extractMin();
        int currL = minNode.val;
        int currR = currMax;

        if (!hasBest || (currR - currL < bestR - bestL) ||
            (currR - currL == bestR - bestL && currL < bestL)) {
            bestL = currL;
            bestR = currR;
            hasBest = true;
        }

        int nextIdx = minNode.elemIdx + 1;
        if (nextIdx >= (int)nums[minNode.listIdx].size()) {
            break;
        }
        int nextVal = nums[minNode.listIdx][nextIdx];
        heap.insert({nextVal, minNode.listIdx, nextIdx});
        if (nextVal > currMax) currMax = nextVal;
    }

    return {bestL, bestR};
}

int main() {
    vector<vector<int>> lists = {
        {4, 10, 15, 24, 26},
        {0, 9, 12, 20},
        {5, 18, 22, 30}
    };
    vector<int> range = smallestRange(lists);
    cout << "Smallest range: [" << range[0] << ", " << range[1] << "]\n";
    return 0;
}
