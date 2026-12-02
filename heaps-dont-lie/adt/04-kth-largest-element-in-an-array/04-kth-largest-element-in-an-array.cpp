#include <iostream>
#include <string>
#include <vector>
#include "../heap_adt.hpp"
using namespace std;

// Black-box HeapADT consumer: uses ONLY push, pop, top, getSize
template <typename MinHeapADT>
int findKthLargest(vector<int> nums, int k) {
    MinHeapADT minHeap;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (minHeap.getSize() < k) {
            minHeap.push(nums[i]);
        } else if (nums[i] > minHeap.top()) {
            minHeap.pop();
            minHeap.push(nums[i]);
        }
    }
    return minHeap.top();
}

int runTest(string label, vector<int> nums, int k, int expected) {
    int resBinary = findKthLargest<BinaryMinHeap<int>>(nums, k);
    int resDary = findKthLargest<DaryMinHeap<int>>(nums, k);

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
    failures += runTest("Test 1 (LC Example 1)", {3, 2, 1, 5, 6, 4}, 2, 5);
    failures += runTest("Test 2 (LC Example 2 - Duplicates)", {3, 2, 3, 1, 2, 4, 5, 5, 6}, 4, 4);
    failures += runTest("Test 3 (k = 1 Max)", {-10, -5, -20, -1}, 1, -1);
    failures += runTest("Test 4 (k = n Min)", {7, 2, 9, 4}, 4, 2);

    return failures == 0 ? 0 : 1;
}
