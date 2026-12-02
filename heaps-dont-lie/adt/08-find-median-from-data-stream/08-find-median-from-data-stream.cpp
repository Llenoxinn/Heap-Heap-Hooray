#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include "../heap_adt.hpp"
using namespace std;

// Black-box Dual-HeapADT consumer: uses ONLY push, pop, top, getSize
template <typename MaxHeapADT, typename MinHeapADT>
class MedianFinder {
private:
    MaxHeapADT lo;
    MinHeapADT hi;

public:
    void addNum(int num) {
        lo.push(num);
        hi.push(lo.pop());
        if (lo.getSize() < hi.getSize()) {
            lo.push(hi.pop());
        }
    }

    double findMedian() {
        if (lo.getSize() > hi.getSize()) {
            return (double)lo.top();
        }
        return ((double)((long long)lo.top() + (long long)hi.top())) / 2.0;
    }
};

template <typename MaxHeapADT, typename MinHeapADT>
vector<double> runMedianSequence(vector<int> stream) {
    MedianFinder<MaxHeapADT, MinHeapADT> mf;
    vector<double> medians;
    for (int i = 0; i < (int)stream.size(); i++) {
        mf.addNum(stream[i]);
        medians.push_back(mf.findMedian());
    }
    return medians;
}

void printDoubles(vector<double> v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]";
}

int runTest(string label, vector<int> stream, vector<double> expected) {
    vector<double> resBinary = runMedianSequence<BinaryMaxHeap<int>, BinaryMinHeap<int>>(stream);
    vector<double> resDary = runMedianSequence<DaryMaxHeap<int>, DaryMinHeap<int>>(stream);

    cout << label << "\n  BinaryHeap: ";
    printDoubles(resBinary);
    cout << "\n  DaryHeap  : ";
    printDoubles(resDary);
    cout << "\n";

    if (resBinary.size() != expected.size() || resDary.size() != expected.size()) {
        cout << "  SIZE MISMATCH!\n";
        return 1;
    }
    for (int i = 0; i < (int)expected.size(); i++) {
        if (fabs(resBinary[i] - expected[i]) > 1e-9 || fabs(resDary[i] - expected[i]) > 1e-9) {
            cout << "  VALUE MISMATCH at index " << i << "!\n";
            return 1;
        }
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", {1, 2, 3}, {1.0, 1.5, 2.0});
    failures += runTest("Test 2 (Unsorted 4 Elements)", {5, 2, 10, 4}, {5.0, 3.5, 5.0, 4.5});
    failures += runTest("Test 3 (Negative Descending)", {-1, -2, -3, -4}, {-1.0, -1.5, -2.0, -2.5});
    failures += runTest("Test 4 (INT_MAX Overflow Guard)",
                        {2147483647, 2147483647},
                        {2147483647.0, 2147483647.0});

    return failures == 0 ? 0 : 1;
}
