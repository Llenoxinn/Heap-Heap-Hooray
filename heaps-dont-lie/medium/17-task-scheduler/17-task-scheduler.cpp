#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct CooldownEntry {
    int remaining;
    int readyTime;
};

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
            int child = curr * 2;
            if (child + 1 <= size && items[child + 1] > items[child]) {
                child++;
            }
            if (items[child] > x) {
                items[curr] = items[child];
                curr = child;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MaxHeap() {
        items.push_back(0); // 1-indexed sentinel
        size = 0;
    }

    void insert(int x) {
        size++;
        if (size < (int)items.size()) {
            items[size] = x;
        } else {
            items.push_back(x);
        }
        heapifyUp(size);
    }

    int extractMax() {
        if (size == 0) {
            return 0;
        }
        int topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) {
            maxHeapify(1);
        }
        return topVal;
    }

    bool isEmpty() {
        return size == 0;
    }
};

// Approach 1: Custom MaxHeap + Vector-backed FIFO CooldownQueue — O(T) time, O(1) space
int leastIntervalHeap(vector<char> tasks, int n) {
    if (tasks.empty()) {
        return 0;
    }

    int freq[26];
    for (int i = 0; i < 26; i++) {
        freq[i] = 0;
    }
    for (int i = 0; i < (int)tasks.size(); i++) {
        freq[tasks[i] - 'A']++;
    }

    MaxHeap ready;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            ready.insert(freq[i]);
        }
    }

    vector<CooldownEntry> cooldown;
    int head = 0;
    int time = 0;

    while (!ready.isEmpty() || head < (int)cooldown.size()) {
        time++;
        if (!ready.isEmpty()) {
            int rem = ready.extractMax() - 1;
            if (rem > 0) {
                cooldown.push_back({rem, time + n});
            }
        }
        if (head < (int)cooldown.size() && cooldown[head].readyTime == time) {
            ready.insert(cooldown[head].remaining);
            head++;
        }
    }

    return time;
}

// Approach 2: Greedy Frame Math Formula — O(m) time, O(1) space
int leastIntervalMath(vector<char> tasks, int n) {
    int m = (int)tasks.size();
    if (m == 0) {
        return 0;
    }

    int freq[26];
    for (int i = 0; i < 26; i++) {
        freq[i] = 0;
    }
    int maxFreq = 0;
    for (int i = 0; i < m; i++) {
        int idx = tasks[i] - 'A';
        freq[idx]++;
        if (freq[idx] > maxFreq) {
            maxFreq = freq[idx];
        }
    }

    int countMax = 0;
    for (int i = 0; i < 26; i++) {
        if (freq[i] == maxFreq) {
            countMax++;
        }
    }

    int frameSlots = (maxFreq - 1) * (n + 1) + countMax;
    return m > frameSlots ? m : frameSlots;
}

int runTest(string label, vector<char> tasks, int n, int expected) {
    int ansHeap = leastIntervalHeap(tasks, n);
    int ansMath = leastIntervalMath(tasks, n);

    cout << label << " -> Heap: " << ansHeap << ", Math: " << ansMath
         << " (Expected: " << expected << ")\n";

    if (ansHeap != expected || ansMath != expected) {
        cout << "  MISMATCH!\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", {'A', 'A', 'A', 'B', 'B', 'B'}, 2, 8);
    failures += runTest("Test 2 (LC Example 2)", {'A', 'C', 'A', 'B', 'D', 'B'}, 1, 6);
    failures += runTest("Test 3 (LC Example 3)", {'A', 'A', 'A', 'B', 'B', 'B'}, 3, 10);
    failures += runTest("Test 4 (Zero Cooldown)", {'A', 'A', 'A', 'B', 'B', 'C'}, 0, 6);
    failures += runTest("Test 5 (Single Task Repeated)", {'Z', 'Z', 'Z'}, 2, 7);

    return failures == 0 ? 0 : 1;
}
