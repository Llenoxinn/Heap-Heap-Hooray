#include <iostream>
#define MAX_NODES 200
#define MAX_LISTS 32
using namespace std;

struct FrontierNode {
    int val;
    int nodeIdx;
};

class MinHeap {
private:
    FrontierNode items[MAX_LISTS];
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
        size = 0;
    }

    bool insert(FrontierNode node) {
        if (size < MAX_LISTS - 1) {
            items[++size] = node;
            heapifyUp(size);
            return true;
        }
        return false;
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

// Index-based linked list pool (no Node* parameters or dynamic allocation)
class LinkedListPool {
private:
    int val[MAX_NODES];
    int nextNode[MAX_NODES];
    int nodeCount;

public:
    LinkedListPool() {
        nodeCount = 0;
    }

    int buildList(int arr[], int n) {
        int head = -1;
        int tail = -1;
        for (int i = 0; i < n; i++) {
            int id = nodeCount++;
            val[id] = arr[i];
            nextNode[id] = -1;
            if (head == -1) {
                head = id;
                tail = id;
            } else {
                nextNode[tail] = id;
                tail = id;
            }
        }
        return head;
    }

    int mergeKLists(int heads[], int k) {
        MinHeap heap;
        for (int i = 0; i < k; i++) {
            if (heads[i] != -1) {
                heap.insert({val[heads[i]], heads[i]});
            }
        }

        int mergedHead = -1;
        int mergedTail = -1;
        while (!heap.isEmpty()) {
            FrontierNode cur = heap.extractMin();
            int id = cur.nodeIdx;
            int nxt = nextNode[id];
            nextNode[id] = -1;

            if (mergedHead == -1) {
                mergedHead = id;
                mergedTail = id;
            } else {
                nextNode[mergedTail] = id;
                mergedTail = id;
            }

            if (nxt != -1) {
                heap.insert({val[nxt], nxt});
            }
        }
        return mergedHead;
    }

    void printList(int head) {
        cout << "[";
        int cur = head;
        while (cur != -1) {
            cout << val[cur];
            cur = nextNode[cur];
            if (cur != -1) cout << ", ";
        }
        cout << "]\n";
    }
};

int main() {
    LinkedListPool pool;
    int a[] = {1, 4, 5};
    int b[] = {1, 3, 4};
    int c[] = {2, 6};

    int heads[3];
    heads[0] = pool.buildList(a, 3);
    heads[1] = pool.buildList(b, 3);
    heads[2] = pool.buildList(c, 2);

    int merged = pool.mergeKLists(heads, 3);
    cout << "Merged: ";
    pool.printList(merged);

    return 0;
}
