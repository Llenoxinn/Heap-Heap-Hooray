#include <iostream>
#include <string>
#include <vector>
#include "../heap_adt.hpp"
using namespace std;

struct Point {
    int x;
    int y;
    long long distSq;
};

struct PointMaxCmp {
    bool isHigherPriority(Point a, Point b) {
        if (a.distSq != b.distSq) {
            return a.distSq > b.distSq;
        }
        if (a.x != b.x) {
            return a.x > b.x;
        }
        return a.y > b.y;
    }
};

// Black-box HeapADT consumer: uses ONLY push, pop, top, getSize, isEmpty
template <typename MaxHeapADT>
vector<Point> kClosest(vector<Point> points, int k) {
    vector<Point> result;
    if (k <= 0 || points.empty()) {
        return result;
    }

    MaxHeapADT maxHeap;
    PointMaxCmp cmp;
    for (int i = 0; i < (int)points.size(); i++) {
        Point p = points[i];
        p.distSq = 1LL * p.x * p.x + 1LL * p.y * p.y;

        if (maxHeap.getSize() < k) {
            maxHeap.push(p);
        } else if (cmp.isHigherPriority(maxHeap.top(), p)) {
            maxHeap.pop();
            maxHeap.push(p);
        }
    }

    while (!maxHeap.isEmpty()) {
        result.push_back(maxHeap.pop());
    }
    int left = 0;
    int right = (int)result.size() - 1;
    while (left < right) {
        Point tmp = result[left];
        result[left] = result[right];
        result[right] = tmp;
        left++;
        right--;
    }
    return result;
}

bool samePoints(vector<Point> a, vector<Point> b) {
    if (a.size() != b.size()) return false;
    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i].x != b[i].x || a[i].y != b[i].y) return false;
    }
    return true;
}

void printPoints(vector<Point> pts) {
    cout << "[";
    for (int i = 0; i < (int)pts.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "(" << pts[i].x << ", " << pts[i].y << ")";
    }
    cout << "]";
}

int runTest(string label, vector<Point> pts, int k, vector<Point> expected) {
    vector<Point> resBinary = kClosest<BinaryHeap<Point, PointMaxCmp>>(pts, k);
    vector<Point> resDary = kClosest<DaryHeap<Point, PointMaxCmp>>(pts, k);

    cout << label << "\n  BinaryHeap: ";
    printPoints(resBinary);
    cout << "\n  DaryHeap  : ";
    printPoints(resDary);
    cout << "\n";

    if (!samePoints(resBinary, expected) || !samePoints(resDary, expected)) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;

    failures += runTest("Test 1 (LC Example 1)",
                        {{1, 3, 0}, {-2, 2, 0}}, 1,
                        {{-2, 2, 0}});

    failures += runTest("Test 2 (LC Example 2)",
                        {{3, 3, 0}, {5, -1, 0}, {-2, 4, 0}}, 2,
                        {{3, 3, 0}, {-2, 4, 0}});

    failures += runTest("Test 3 (Origin + Ties)",
                        {{0, 0, 0}, {1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {2, 2, 0}}, 3,
                        {{0, 0, 0}, {-1, 0, 0}, {0, 1, 0}});

    failures += runTest("Test 4 (Large Coordinates Overflow Guard)",
                        {{100000, 100000, 0}, {3, 4, 0}, {100000, -100000, 0}}, 1,
                        {{3, 4, 0}});

    return failures == 0 ? 0 : 1;
}
