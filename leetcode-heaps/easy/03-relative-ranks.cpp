#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Athlete {
    int score;
    int index;
};

class MaxHeap {
private:
    vector<Athlete> items;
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
        items.push_back({0, -1});
        size = 0;
    }

    void insert(Athlete a) {
        if (size + 1 < (int)items.size()) {
            items[++size] = a;
        } else {
            items.push_back(a);
            size++;
        }
        heapifyUp(size);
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

vector<string> findRelativeRanks(vector<int>& score) {
    int n = (int)score.size();
    MaxHeap heap;
    for (int i = 0; i < n; i++) {
        heap.insert({score[i], i});
    }

    vector<string> result(n);
    int rank = 1;
    while (!heap.isEmpty()) {
        Athlete top = heap.extractMax();
        if (rank == 1) result[top.index] = "Gold Medal";
        else if (rank == 2) result[top.index] = "Silver Medal";
        else if (rank == 3) result[top.index] = "Bronze Medal";
        else result[top.index] = to_string(rank);
        rank++;
    }
    return result;
}

int main() {
    vector<int> scores = {10, 3, 8, 9, 4};
    vector<string> ranks = findRelativeRanks(scores);

    cout << "Ranks: [";
    for (int i = 0; i < (int)ranks.size(); i++) {
        cout << "\"" << ranks[i] << "\"";
        if (i + 1 < (int)ranks.size()) cout << ", ";
    }
    cout << "]\n";

    return 0;
}
