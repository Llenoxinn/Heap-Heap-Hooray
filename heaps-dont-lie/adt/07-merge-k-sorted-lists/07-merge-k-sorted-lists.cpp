#include <iostream>
#include <string>
#include <vector>
#include "../heap_adt.hpp"
using namespace std;

struct ListEntry {
    int val;
    int listIdx;
    int elemIdx;
};

struct EntryMinCmp {
    bool isHigherPriority(ListEntry a, ListEntry b) {
        if (a.val != b.val) {
            return a.val < b.val;
        }
        return a.listIdx < b.listIdx;
    }
};

// Black-box HeapADT consumer (index-based, zero Node*): uses ONLY push, pop, isEmpty
template <typename MinHeapADT>
vector<int> mergeKLists(vector<vector<int>> lists) {
    vector<int> merged;
    MinHeapADT minHeap;

    for (int i = 0; i < (int)lists.size(); i++) {
        if (!lists[i].empty()) {
            minHeap.push({lists[i][0], i, 0});
        }
    }

    while (!minHeap.isEmpty()) {
        ListEntry e = minHeap.pop();
        merged.push_back(e.val);
        int nextIdx = e.elemIdx + 1;
        if (nextIdx < (int)lists[e.listIdx].size()) {
            minHeap.push({lists[e.listIdx][nextIdx], e.listIdx, nextIdx});
        }
    }

    return merged;
}

void printVec(vector<int> v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

int runTest(string label, vector<vector<int>> lists, vector<int> expected) {
    vector<int> resBinary = mergeKLists<BinaryHeap<ListEntry, EntryMinCmp>>(lists);
    vector<int> resDary = mergeKLists<DaryHeap<ListEntry, EntryMinCmp>>(lists);

    cout << label << "\n  BinaryHeap: ";
    printVec(resBinary);
    cout << "\n  DaryHeap  : ";
    printVec(resDary);
    cout << "\n";

    if (resBinary != expected || resDary != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)",
                        {{1, 4, 5}, {1, 3, 4}, {2, 6}},
                        {1, 1, 2, 3, 4, 4, 5, 6});
    failures += runTest("Test 2 (Empty Lists)", {}, {});
    failures += runTest("Test 3 (Nested Empty Lists)", {{}, {-3, 2}, {}, {-5, 0, 10}}, {-5, -3, 0, 2, 10});
    failures += runTest("Test 4 (Single List)", {{1, 2, 3}}, {1, 2, 3});

    return failures == 0 ? 0 : 1;
}
