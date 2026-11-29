#include <iostream>
#define MAX 200
using namespace std;

struct Building {
    int left;
    int right;
    int height;
};

struct Event {
    int x;
    int height;
    int type; // 0 = start, 1 = end
    int id;
};

struct HeapItem {
    int height;
    int id;
};

struct Point {
    int x;
    int y;
};

bool compareEvents(Event a, Event b) {
    if (a.x != b.x) return a.x < b.x;
    if (a.type != b.type) return a.type < b.type;
    if (a.type == 0) return a.height > b.height;
    return a.height < b.height;
}

void swapEvents(Event& a, Event& b) {
    Event t = a;
    a = b;
    b = t;
}

int partitionEvents(Event arr[], int low, int high) {
    Event pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (compareEvents(arr[j], pivot)) {
            i++;
            swapEvents(arr[i], arr[j]);
        }
    }
    swapEvents(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortEvents(Event arr[], int low, int high) {
    if (low < high) {
        int pi = partitionEvents(arr, low, high);
        quickSortEvents(arr, low, pi - 1);
        quickSortEvents(arr, pi + 1, high);
    }
}

class MaxHeap {
private:
    HeapItem items[MAX];
    int size;

    void heapifyUp(int curr) {
        HeapItem x = items[curr];
        while (curr / 2 > 0 && x.height > items[curr / 2].height) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void maxHeapify(int curr) {
        HeapItem x = items[curr];
        while (curr * 2 <= size) {
            int largest = curr * 2;
            if (largest + 1 <= size && items[largest + 1].height > items[largest].height) {
                largest++;
            }
            if (items[largest].height > x.height) {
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
        size = 0;
    }

    bool insert(HeapItem item) {
        if (size < MAX - 1) {
            items[++size] = item;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    HeapItem getMax() {
        return items[1];
    }

    HeapItem extractMax() {
        HeapItem top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return top;
    }

    bool isEmpty() {
        return size == 0;
    }
};

void getSkyline(Building buildings[], int n, Point skyline[], int& skylineCount) {
    Event events[MAX];
    int eventCount = 0;
    bool active[MAX];

    for (int i = 0; i < n; i++) {
        active[i] = false;
        events[eventCount++] = {buildings[i].left, buildings[i].height, 0, i};
        events[eventCount++] = {buildings[i].right, buildings[i].height, 1, i};
    }

    quickSortEvents(events, 0, eventCount - 1);

    MaxHeap activeHeights;
    activeHeights.insert({0, -1});

    skylineCount = 0;
    int prevMax = 0;

    for (int i = 0; i < eventCount; i++) {
        Event e = events[i];
        if (e.type == 0) {
            active[e.id] = true;
            activeHeights.insert({e.height, e.id});
        } else {
            active[e.id] = false;
        }

        while (!activeHeights.isEmpty() && activeHeights.getMax().id != -1 &&
               !active[activeHeights.getMax().id]) {
            activeHeights.extractMax();
        }

        int currMax = activeHeights.getMax().height;
        if (currMax != prevMax) {
            skyline[skylineCount++] = {e.x, currMax};
            prevMax = currMax;
        }
    }
}

int main() {
    Building buildings[5] = {
        {2, 9, 10},
        {3, 7, 15},
        {5, 12, 12},
        {15, 20, 10},
        {19, 24, 8}
    };
    Point ans[MAX];
    int ansCount = 0;

    getSkyline(buildings, 5, ans, ansCount);

    cout << "Skyline: [";
    for (int i = 0; i < ansCount; i++) {
        cout << "[" << ans[i].x << ", " << ans[i].y << "]";
        if (i + 1 < ansCount) cout << ", ";
    }
    cout << "]\n";
    return 0;
}
