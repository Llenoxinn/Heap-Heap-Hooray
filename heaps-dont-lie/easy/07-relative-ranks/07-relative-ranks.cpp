#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Athlete {
    int score;
    int idx;
};

class MaxHeap {
private:
    vector<Athlete> items;
    int size;

    void heapifyUp(int curr) {
        Athlete a = items[curr];
        while (curr / 2 > 0 && a.score > items[curr / 2].score) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = a;
    }

    void maxHeapify(int curr) {
        Athlete a = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && items[child + 1].score > items[child].score) {
                child++;
            }
            if (items[child].score > a.score) {
                items[curr] = items[child];
                curr = child;
            } else {
                break;
            }
        }
        items[curr] = a;
    }

public:
    MaxHeap() {
        items.push_back({0, -1}); // 1-indexed sentinel
        size = 0;
    }

    void insert(Athlete a) {
        size++;
        if (size < (int)items.size()) {
            items[size] = a;
        } else {
            items.push_back(a);
        }
        heapifyUp(size);
    }

    Athlete extractMax() {
        if (size == 0) {
            return {0, -1};
        }
        Athlete topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) {
            maxHeapify(1);
        }
        return topVal;
    }

    bool isEmpty() {
        return size == 0;
    }
};

string rankLabel(int rank) {
    if (rank == 1) return "Gold Medal";
    if (rank == 2) return "Silver Medal";
    if (rank == 3) return "Bronze Medal";
    return to_string(rank);
}

// Approach 1: Custom Max-Heap of (score, idx) — O(n log n) time, O(n) space
vector<string> findRelativeRanksHeap(vector<int> score) {
    int n = (int)score.size();
    vector<string> result(n);
    MaxHeap heap;

    for (int i = 0; i < n; i++) {
        heap.insert({score[i], i});
    }

    int rank = 1;
    while (!heap.isEmpty()) {
        Athlete top = heap.extractMax();
        result[top.idx] = rankLabel(rank);
        rank++;
    }

    return result;
}

// Approach 2: Direct-Address Bucket Sweep — O(n + M) time, O(M) space for bounded non-negative scores
vector<string> findRelativeRanksBucket(vector<int> score) {
    int n = (int)score.size();
    vector<string> result(n);
    if (n == 0) return result;

    int maxScore = 0;
    int minScore = score[0];
    for (int i = 0; i < n; i++) {
        if (score[i] > maxScore) maxScore = score[i];
        if (score[i] < minScore) minScore = score[i];
    }

    if (minScore < 0 || maxScore > 200000) {
        return findRelativeRanksHeap(score);
    }

    vector<int> scoreToIdx(maxScore + 1, -1);
    for (int i = 0; i < n; i++) {
        scoreToIdx[score[i]] = i;
    }

    int rank = 1;
    for (int s = maxScore; s >= 0; s--) {
        if (scoreToIdx[s] != -1) {
            result[scoreToIdx[s]] = rankLabel(rank);
            rank++;
        }
    }

    return result;
}

void printLabels(vector<string> labels) {
    cout << "[";
    for (int i = 0; i < (int)labels.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "\"" << labels[i] << "\"";
    }
    cout << "]";
}

int runTest(string label, vector<int> score, vector<string> expected) {
    vector<string> resHeap = findRelativeRanksHeap(score);
    vector<string> resBucket = findRelativeRanksBucket(score);

    cout << label << "\n  Heap  : ";
    printLabels(resHeap);
    cout << "\n  Bucket: ";
    printLabels(resBucket);
    cout << "\n";

    if (resHeap != expected || resBucket != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (Descending 1..5)", {5, 4, 3, 2, 1},
                        {"Gold Medal", "Silver Medal", "Bronze Medal", "4", "5"});
    failures += runTest("Test 2 (Unsorted 5 Athletes)", {10, 3, 8, 9, 4},
                        {"Gold Medal", "5", "Bronze Medal", "Silver Medal", "4"});
    failures += runTest("Test 3 (Single Athlete)", {42}, {"Gold Medal"});
    failures += runTest("Test 4 (Includes Zero Score)", {0, 100, 50},
                        {"Bronze Medal", "Gold Medal", "Silver Medal"});

    return failures == 0 ? 0 : 1;
}
