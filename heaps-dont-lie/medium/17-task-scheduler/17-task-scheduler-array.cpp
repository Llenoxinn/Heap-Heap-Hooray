#include <iostream>
#define MAX 128
using namespace std;

struct CooldownEntry {
    int remaining;
    int readyTime;
};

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
        size = 0;
    }

    bool insert(int x) {
        if (size >= MAX - 1) {
            return false;
        }
        items[++size] = x;
        heapifyUp(size);
        return true;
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

// Approach 1: Raw-Array MaxHeap + Circular Buffer CooldownQueue — O(T) time, O(1) space
int leastIntervalHeap(char tasks[], int m, int n) {
    if (m <= 0) {
        return 0;
    }

    int freq[26];
    for (int i = 0; i < 26; i++) {
        freq[i] = 0;
    }
    for (int i = 0; i < m; i++) {
        freq[tasks[i] - 'A']++;
    }

    MaxHeap ready;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            ready.insert(freq[i]);
        }
    }

    CooldownEntry q[MAX];
    int head = 0;
    int tail = 0;
    int qCount = 0;
    int time = 0;

    while (!ready.isEmpty() || qCount > 0) {
        time++;
        if (!ready.isEmpty()) {
            int rem = ready.extractMax() - 1;
            if (rem > 0) {
                q[tail] = {rem, time + n};
                tail = (tail + 1) % MAX;
                qCount++;
            }
        }
        if (qCount > 0 && q[head].readyTime == time) {
            ready.insert(q[head].remaining);
            head = (head + 1) % MAX;
            qCount--;
        }
    }

    return time;
}

// Approach 2: Greedy Frame Math Formula — O(m) time, O(1) space
int leastIntervalMath(char tasks[], int m, int n) {
    if (m <= 0) {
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

int verifyCase(char tasks[], int m, int n, int expected) {
    int ansHeap = leastIntervalHeap(tasks, m, n);
    int ansMath = leastIntervalMath(tasks, m, n);
    cout << "Heap: " << ansHeap << ", Math: " << ansMath
         << " (Expected: " << expected << ")\n";
    return (ansHeap == expected && ansMath == expected) ? 0 : 1;
}

int main() {
    int failures = 0;

    char t1[] = {'A', 'A', 'A', 'B', 'B', 'B'};
    cout << "Test 1 (LC Example 1) -> ";
    failures += verifyCase(t1, 6, 2, 8);

    char t2[] = {'A', 'C', 'A', 'B', 'D', 'B'};
    cout << "Test 2 (LC Example 2) -> ";
    failures += verifyCase(t2, 6, 1, 6);

    char t3[] = {'A', 'A', 'A', 'B', 'B', 'B'};
    cout << "Test 3 (LC Example 3) -> ";
    failures += verifyCase(t3, 6, 3, 10);

    char t4[] = {'A', 'A', 'A', 'B', 'B', 'C'};
    cout << "Test 4 (Zero Cooldown) -> ";
    failures += verifyCase(t4, 6, 0, 6);

    char t5[] = {'Z', 'Z', 'Z'};
    cout << "Test 5 (Single Task Repeated) -> ";
    failures += verifyCase(t5, 3, 2, 7);

    return failures == 0 ? 0 : 1;
}
