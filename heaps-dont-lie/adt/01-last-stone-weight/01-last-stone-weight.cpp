#include <iostream>
#include <string>
#include <vector>
#include "../heap_adt.hpp"
using namespace std;

// Black-box HeapADT consumer: touches ONLY push, pop, getSize, isEmpty
template <typename MaxHeapADT>
int lastStoneWeight(vector<int> stones) {
    MaxHeapADT heap;
    for (int i = 0; i < (int)stones.size(); i++) {
        heap.push(stones[i]);
    }

    while (heap.getSize() > 1) {
        int y = heap.pop();
        int x = heap.pop();
        if (y != x) {
            heap.push(y - x);
        }
    }

    return heap.isEmpty() ? 0 : heap.pop();
}

int runTest(string label, vector<int> stones, int expected) {
    int resBinary = lastStoneWeight<BinaryMaxHeap<int>>(stones);
    int resDary = lastStoneWeight<DaryMaxHeap<int>>(stones);

    cout << label << " -> BinaryHeap: " << resBinary << ", DaryHeap(4-ary): " << resDary
         << " (Expected: " << expected << ")\n";

    if (resBinary != expected || resDary != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", {2, 7, 4, 1, 8, 1}, 1);
    failures += runTest("Test 2 (Single Stone)", {1}, 1);
    failures += runTest("Test 3 (Equal Pair)", {5, 5}, 0);
    failures += runTest("Test 4 (Empty Input)", {}, 0);
    failures += runTest("Test 5 (Chain Cancel)", {9, 3, 2, 10}, 0);

    return failures == 0 ? 0 : 1;
}
