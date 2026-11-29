#include <iostream>
#define MAX 64
using namespace std;

class MaxHeap {
private:
    int items[MAX];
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
        size = 0;
    }

    bool insert(int val) {
        if (size < MAX - 1) {
            items[++size] = val;
            heapifyUp(size);
            return true;
        }
        return false;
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

struct CooldownEntry {
    int remaining;
    int readyTime;
};

int leastInterval(char tasks[], int len, int n) {
    int freq[26];
    for (int i = 0; i < 26; i++) freq[i] = 0;
    for (int i = 0; i < len; i++) {
        freq[tasks[i] - 'A']++;
    }

    MaxHeap ready;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) ready.insert(freq[i]);
    }

    // Circular queue for cooldown entries (at most 26 active tasks at once)
    CooldownEntry cooldown[MAX];
    int head = 0;
    int tail = 0;
    int qCount = 0;
    int time = 0;

    while (!ready.isEmpty() || qCount > 0) {
        time++;
        if (!ready.isEmpty()) {
            int cnt = ready.extractMax() - 1;
            if (cnt > 0) {
                cooldown[tail] = {cnt, time + n};
                tail = (tail + 1) % MAX;
                qCount++;
            }
        }
        if (qCount > 0 && cooldown[head].readyTime == time) {
            ready.insert(cooldown[head].remaining);
            head = (head + 1) % MAX;
            qCount--;
        }
    }

    return time;
}

int main() {
    char t1[] = {'A', 'A', 'A', 'B', 'B', 'B'};
    cout << "Test 1 (n=2) -> " << leastInterval(t1, 6, 2) << "\n";

    char t2[] = {'A', 'C', 'A', 'B', 'D', 'B'};
    cout << "Test 2 (n=1) -> " << leastInterval(t2, 6, 1) << "\n";

    char t3[] = {'A', 'A', 'A', 'B', 'B', 'B'};
    cout << "Test 3 (n=3) -> " << leastInterval(t3, 6, 3) << "\n";

    return 0;
}
