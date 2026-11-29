#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

struct Event {
    int x;
    int height;
    int type; // 0 = start, 1 = end
};

bool compareEvents(Event a, Event b) {
    if (a.x != b.x) return a.x < b.x;
    if (a.type != b.type) return a.type < b.type;
    if (a.type == 0) return a.height > b.height;
    return a.height < b.height;
}

class MaxHeap {
private:
    vector<int> items;
    int size;

    void heapifyUp(int curr) {
        int x = items[curr];
        while (curr / 2 > 0 && x > items[curr / 2]) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void maxHeapify(int curr) {
        int x = items[curr];
        while (curr * 2 <= size) {
            int largest = curr * 2;
            if (largest + 1 <= size && items[largest + 1] > items[largest]) {
                largest++;
            }
            if (items[largest] > x) {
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
        items.push_back(0);
        size = 0;
    }

    void insert(int val) {
        if (size + 1 < (int)items.size()) {
            items[++size] = val;
        } else {
            items.push_back(val);
            size++;
        }
        heapifyUp(size);
    }

    int getMax() {
        return items[1];
    }

    int extractMax() {
        int top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return top;
    }

    bool isEmpty() {
        return size == 0;
    }
};

vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
    vector<Event> events;
    for (int i = 0; i < (int)buildings.size(); i++) {
        events.push_back({buildings[i][0], buildings[i][2], 0});
        events.push_back({buildings[i][1], buildings[i][2], 1});
    }
    sort(events.begin(), events.end(), compareEvents);

    MaxHeap activeHeights;
    activeHeights.insert(0);
    unordered_map<int, int> delayed;

    vector<vector<int>> skyline;
    int prevMax = 0;

    for (int i = 0; i < (int)events.size(); i++) {
        Event e = events[i];
        if (e.type == 0) {
            activeHeights.insert(e.height);
        } else {
            delayed[e.height]++;
        }

        while (!activeHeights.isEmpty() && delayed[activeHeights.getMax()] > 0) {
            int top = activeHeights.extractMax();
            delayed[top]--;
        }

        int currMax = activeHeights.getMax();
        if (currMax != prevMax) {
            skyline.push_back({e.x, currMax});
            prevMax = currMax;
        }
    }
    return skyline;
}

int main() {
    vector<vector<int>> buildings = {
        {2, 9, 10},
        {3, 7, 15},
        {5, 12, 12},
        {15, 20, 10},
        {19, 24, 8}
    };
    vector<vector<int>> ans = getSkyline(buildings);

    cout << "Skyline: [";
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << "[" << ans[i][0] << ", " << ans[i][1] << "]";
        if (i + 1 < (int)ans.size()) cout << ", ";
    }
    cout << "]\n";
    return 0;
}
