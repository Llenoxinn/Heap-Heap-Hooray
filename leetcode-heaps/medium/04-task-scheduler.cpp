#include <iostream>
#include <vector>
using namespace std;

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

int leastInterval(vector<char>& tasks, int n) {
    int freq[26];
    for (int i = 0; i < 26; i++) freq[i] = 0;
    for (int i = 0; i < (int)tasks.size(); i++) {
        freq[tasks[i] - 'A']++;
    }

    MaxHeap ready;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) ready.insert(freq[i]);
    }

    vector<CooldownEntry> cooldown;
    int head = 0;
    int time = 0;

    while (!ready.isEmpty() || head < (int)cooldown.size()) {
        time++;
        if (!ready.isEmpty()) {
            int cnt = ready.extractMax() - 1;
            if (cnt > 0) {
                cooldown.push_back({cnt, time + n});
            }
        }
        if (head < (int)cooldown.size() && cooldown[head].readyTime == time) {
            ready.insert(cooldown[head].remaining);
            head++;
        }
    }

    return time;
}

int main() {
    vector<char> t1 = {'A', 'A', 'A', 'B', 'B', 'B'};
    cout << "Test 1 (n=2) -> " << leastInterval(t1, 2) << "\n";

    vector<char> t2 = {'A', 'C', 'A', 'B', 'D', 'B'};
    cout << "Test 2 (n=1) -> " << leastInterval(t2, 1) << "\n";

    vector<char> t3 = {'A', 'A', 'A', 'B', 'B', 'B'};
    cout << "Test 3 (n=3) -> " << leastInterval(t3, 3) << "\n";

    return 0;
}
