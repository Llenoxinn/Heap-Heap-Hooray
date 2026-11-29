#include <iostream>
#define MAX 200
using namespace std;

struct Athlete {
    int score;
    int index;
};

class MaxHeap {
private:
    Athlete items[MAX];
    int size;

    void heapifyUp(int curr) {
        Athlete x = items[curr];
        while (curr / 2 > 0 && x.score > items[curr / 2].score) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void maxHeapify(int curr) {
        Athlete x = items[curr];
        while (curr * 2 <= size) {
            int largest = curr * 2;
            if (largest + 1 <= size && items[largest + 1].score > items[largest].score) {
                largest++;
            }
            if (items[largest].score > x.score) {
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
        size = 0;
    }

    bool insert(Athlete a) {
        if (size < MAX - 1) {
            items[++size] = a;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    Athlete extractMax() {
        Athlete top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return top;
    }

    bool isEmpty() {
        return size == 0;
    }
};

void computeRanks(int score[], int n, int rankOut[]) {
    MaxHeap heap;
    for (int i = 0; i < n; i++) {
        heap.insert({score[i], i});
    }

    int rank = 1;
    while (!heap.isEmpty()) {
        Athlete top = heap.extractMax();
        rankOut[top.index] = rank;
        rank++;
    }
}

void printRankLabel(int rank) {
    if (rank == 1) cout << "\"Gold Medal\"";
    else if (rank == 2) cout << "\"Silver Medal\"";
    else if (rank == 3) cout << "\"Bronze Medal\"";
    else cout << "\"" << rank << "\"";
}

int main() {
    int scores[] = {10, 3, 8, 9, 4};
    int n = 5;
    int ranks[MAX];

    computeRanks(scores, n, ranks);

    cout << "Ranks: [";
    for (int i = 0; i < n; i++) {
        printRankLabel(ranks[i]);
        if (i + 1 < n) cout << ", ";
    }
    cout << "]\n";

    return 0;
}
