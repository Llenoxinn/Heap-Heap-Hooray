#include <iostream>
#include <string>
#include <vector>
#include "../heap_adt.hpp"
using namespace std;

// Black-box HeapADT consumer: uses ONLY push, pop, top, getSize
template <typename MinHeapADT>
class KthLargestStream {
private:
    MinHeapADT minHeap;
    int kCap;

public:
    KthLargestStream(int k, vector<int> nums) {
        kCap = k;
        for (int i = 0; i < (int)nums.size(); i++) {
            add(nums[i]);
        }
    }

    int add(int val) {
        if (minHeap.getSize() < kCap) {
            minHeap.push(val);
        } else if (val > minHeap.top()) {
            minHeap.pop();
            minHeap.push(val);
        }
        return minHeap.top();
    }
};

template <typename MinHeapADT>
vector<int> simulateStream(int k, vector<int> initial, vector<int> adds) {
    KthLargestStream<MinHeapADT> stream(k, initial);
    vector<int> outputs;
    for (int i = 0; i < (int)adds.size(); i++) {
        outputs.push_back(stream.add(adds[i]));
    }
    return outputs;
}

void printVec(vector<int> v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

int runTest(string label, int k, vector<int> initial, vector<int> adds, vector<int> expected) {
    vector<int> resBinary = simulateStream<BinaryMinHeap<int>>(k, initial, adds);
    vector<int> resDary = simulateStream<DaryMinHeap<int>>(k, initial, adds);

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
                        3, {4, 5, 8, 2}, {3, 5, 10, 9, 4},
                        {4, 5, 5, 8, 8});

    failures += runTest("Test 2 (Empty Init + Negatives)",
                        1, {}, {-3, -2, -4, 0, 4},
                        {-3, -2, -2, 0, 4});

    failures += runTest("Test 3 (Initially K - 1 Elements)",
                        3, {10, 5}, {2, 8, 12},
                        {2, 5, 8});

    failures += runTest("Test 4 (Duplicate Heavy Stream)",
                        2, {5, 5, 5}, {5, 6, 6, 4},
                        {5, 5, 6, 6});

    return failures == 0 ? 0 : 1;
}
