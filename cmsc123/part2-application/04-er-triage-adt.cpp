#include <iostream>
#define MAX 50
using namespace std;

struct Patient {
    int id;
    int severity;     // smaller = more urgent
    int arrivalOrder; // smaller = arrived earlier (FIFO tie-break)
};

bool higherPriority(Patient a, Patient b) {
    if (a.severity != b.severity) return a.severity < b.severity;
    return a.arrivalOrder < b.arrivalOrder;
}

class PatientMinHeap {
private:
    Patient items[MAX];
    int size;

    void heapifyUp(int curr) {
        Patient x = items[curr];
        while (curr / 2 > 0 && higherPriority(x, items[curr / 2])) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        Patient x = items[curr];
        while (curr * 2 <= size) {
            int s = curr * 2;
            if (s + 1 <= size && higherPriority(items[s + 1], items[s])) s++;
            if (higherPriority(items[s], x)) {
                items[curr] = items[s];
                curr = s;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    PatientMinHeap() { size = 0; }
    bool insert(Patient p) {
        if (size >= MAX - 1) return false;
        items[++size] = p;
        heapifyUp(size);
        return true;
    }
    Patient extractMin() {
        Patient top = items[1];
        items[1] = items[size--];
        if (size > 0) minHeapify(1);
        return top;
    }
    bool isEmpty() { return size == 0; }
    int getSize() { return size; }
};

struct Event {
    int type;     // 0 = ARRIVE, 1 = TREAT
    int id;
    int severity;
};

// --- Part 2 Application: Uses ONLY Public PatientMinHeap ADT ---
void simulateER(Event events[], int eventCount, int treatedIds[], int& treatedCount) {
    PatientMinHeap erQueue;
    int clock = 0;
    treatedCount = 0;

    for (int i = 0; i < eventCount; i++) {
        if (events[i].type == 0) {
            clock++;
            erQueue.insert({events[i].id, events[i].severity, clock});
        } else {
            if (!erQueue.isEmpty()) {
                Patient next = erQueue.extractMin();
                treatedIds[treatedCount++] = next.id;
            }
        }
    }
}

int main() {
    Event events[8] = {
        {0, 101, 3}, // ARRIVE #101 (sev 3)
        {0, 102, 1}, // ARRIVE #102 (sev 1)
        {0, 103, 1}, // ARRIVE #103 (sev 1, arrived after #102)
        {1, 0, 0},   // TREAT -> #102
        {0, 104, 2}, // ARRIVE #104 (sev 2)
        {1, 0, 0},   // TREAT -> #103
        {1, 0, 0},   // TREAT -> #104
        {1, 0, 0}    // TREAT -> #101
    };

    int treated[MAX];
    int count = 0;
    simulateER(events, 8, treated, count);

    cout << "Treatment order: ";
    for (int i = 0; i < count; i++) {
        cout << "#" << treated[i];
        if (i + 1 < count) cout << " -> ";
    }
    cout << "\n";
    return 0;
}
