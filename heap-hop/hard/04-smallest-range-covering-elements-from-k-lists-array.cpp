#include <iostream>
#define MAX_LISTS 32
using namespace std;

struct ListNodeItem {
    int val;
    int listIdx;
    int elemIdx;
};

class MinHeap {
private:
    ListNodeItem items[MAX_LISTS];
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
        size = 0;
    }

    bool insert(ListNodeItem node) {
        if (size < MAX_LISTS - 1) {
            items[++size] = node;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    ListNodeItem extractMin() {
        ListNodeItem top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }
};

void smallestRange(int lists[][10], int sizes[], int k, int& bestL, int& bestR) {
    MinHeap heap;
    int currMax = lists[0][0];

    for (int i = 0; i < k; i++) {
        heap.insert({lists[i][0], i, 0});
        if (lists[i][0] > currMax) currMax = lists[i][0];
    }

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
        if (nextIdx >= sizes[minNode.listIdx]) {
            break;
        }
        int nextVal = lists[minNode.listIdx][nextIdx];
        heap.insert({nextVal, minNode.listIdx, nextIdx});
        if (nextVal > currMax) currMax = nextVal;
    }
}

int main() {
    int lists[3][10] = {
        {4, 10, 15, 24, 26},
        {0, 9, 12, 20},
        {5, 18, 22, 30}
    };
    int sizes[3] = {5, 4, 4};

    int bestL = 0;
    int bestR = 0;
    smallestRange(lists, sizes, 3, bestL, bestR);
    cout << "Smallest range: [" << bestL << ", " << bestR << "]\n";
    return 0;
}
