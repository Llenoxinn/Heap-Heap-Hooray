#include <iostream>
#include <string>
#include <vector>
#include "../heap_adt.hpp"
using namespace std;

long long floorSqrt(long long x) {
    if (x <= 1) {
        return x;
    }
    long long lo = 1;
    long long hi = x;
    long long ans = 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (mid <= x / mid) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

// Black-box HeapADT consumer: uses ONLY push, pop, top, isEmpty
template <typename MaxHeapADT>
long long pickGifts(vector<int> gifts, int k) {
    MaxHeapADT heap;
    for (int i = 0; i < (int)gifts.size(); i++) {
        heap.push((long long)gifts[i]);
    }

    for (int step = 0; step < k; step++) {
        if (heap.isEmpty() || heap.top() <= 1) {
            break;
        }
        long long richest = heap.pop();
        heap.push(floorSqrt(richest));
    }

    long long total = 0;
    while (!heap.isEmpty()) {
        total += heap.pop();
    }
    return total;
}

int runTest(string label, vector<int> gifts, int k, long long expected) {
    long long resBinary = pickGifts<BinaryMaxHeap<long long>>(gifts, k);
    long long resDary = pickGifts<DaryMaxHeap<long long>>(gifts, k);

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
    failures += runTest("Test 1 (LC Example 1)", {25, 64, 9, 4, 100}, 4, 29);
    failures += runTest("Test 2 (All Ones Early Break)", {1, 1, 1, 1}, 4, 4);
    failures += runTest("Test 3 (Large Values Overflow Guard)", {1000000000, 1000000000}, 2, 63244);
    failures += runTest("Test 4 (Zero Seconds)", {10, 20, 30}, 0, 60);

    return failures == 0 ? 0 : 1;
}
