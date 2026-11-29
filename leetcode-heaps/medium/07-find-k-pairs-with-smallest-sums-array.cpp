#include <iostream>
#define MAX 200
using namespace std;

struct PairNode {
    int sum;
    int i;
    int j;
};

struct PairOut {
    int first;
    int second;
};

class MinHeap {
private:
    PairNode items[MAX];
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
        size = 0;
    }

    bool insert(PairNode node) {
        if (size < MAX - 1) {
            items[++size] = node;
            heapifyUp(size);
            return true;
        }
        return false;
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

void kSmallestPairs(int nums1[], int n1, int nums2[], int n2, int k, PairOut out[], int& outCount) {
    outCount = 0;
    if (n1 == 0 || n2 == 0 || k == 0) return;

    MinHeap heap;
    int limit = n1 < k ? n1 : k;
    for (int i = 0; i < limit; i++) {
        heap.insert({nums1[i] + nums2[0], i, 0});
    }

    while (!heap.isEmpty() && outCount < k) {
        PairNode cur = heap.extractMin();
        out[outCount++] = {nums1[cur.i], nums2[cur.j]};
        if (cur.j + 1 < n2) {
            heap.insert({nums1[cur.i] + nums2[cur.j + 1], cur.i, cur.j + 1});
        }
    }
}

int main() {
    int a[] = {1, 7, 11};
    int b[] = {2, 4, 6};
    PairOut ans[MAX];
    int ansCount = 0;

    kSmallestPairs(a, 3, b, 3, 3, ans, ansCount);

    cout << "3 smallest pairs: [";
    for (int i = 0; i < ansCount; i++) {
        cout << "[" << ans[i].first << ", " << ans[i].second << "]";
        if (i + 1 < ansCount) cout << ", ";
    }
    cout << "]\n";
    return 0;
}
