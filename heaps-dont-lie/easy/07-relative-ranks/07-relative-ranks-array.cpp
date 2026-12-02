#include <iostream>
#define MAX 1024
using namespace std;

struct Athlete {
    int score;
    int idx;
};

class MaxHeap {
private:
    Athlete items[MAX];
    int size;

    void heapifyUp(int curr) {
        Athlete a = items[curr];
        while (curr / 2 > 0 && a.score > items[curr / 2].score) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = a;
    }

    void maxHeapify(int curr) {
        Athlete a = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && items[child + 1].score > items[child].score) {
                child++;
            }
            if (items[child].score > a.score) {
                items[curr] = items[child];
                curr = child;
            } else {
                break;
            }
        }
        items[curr] = a;
    }

public:
    MaxHeap() {
        size = 0;
    }

    bool insert(Athlete a) {
        if (size >= MAX - 1) {
            return false;
        }
        items[++size] = a;
        heapifyUp(size);
        return true;
    }

    Athlete extractMax() {
        if (size == 0) {
            Athlete empty = {0, -1};
            return empty;
        }
        Athlete topVal = items[1];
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

void writeChars(char dst[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

void writeIntLabel(int rank, char buf[]) {
    char rev[16];
    int len = 0;
    int val = rank;
    while (val > 0) {
        rev[len++] = (char)('0' + (val % 10));
        val /= 10;
    }
    for (int i = 0; i < len; i++) {
        buf[i] = rev[len - 1 - i];
    }
    buf[len] = '\0';
}

void writeRankLabel(int rank, char buf[]) {
    if (rank == 1) {
        char lbl[] = "Gold Medal";
        writeChars(buf, lbl);
    } else if (rank == 2) {
        char lbl[] = "Silver Medal";
        writeChars(buf, lbl);
    } else if (rank == 3) {
        char lbl[] = "Bronze Medal";
        writeChars(buf, lbl);
    } else {
        writeIntLabel(rank, buf);
    }
}

// Approach 1: Raw-Array Max-Heap of (score, idx) — O(n log n) time, O(n) space
void findRelativeRanksHeap(int score[], int n, char outLabels[MAX][20]) {
    MaxHeap heap;
    for (int i = 0; i < n; i++) {
        Athlete a = {score[i], i};
        heap.insert(a);
    }

    int rank = 1;
    while (!heap.isEmpty()) {
        Athlete top = heap.extractMax();
        writeRankLabel(rank, outLabels[top.idx]);
        rank++;
    }
}

// Approach 2: Raw-Array Direct-Address Bucket Sweep — O(n + M) time, O(M) space
void findRelativeRanksBucket(int score[], int n, char outLabels[MAX][20]) {
    if (n <= 0) {
        return;
    }

    int maxScore = 0;
    int minScore = score[0];
    for (int i = 0; i < n; i++) {
        if (score[i] > maxScore) maxScore = score[i];
        if (score[i] < minScore) minScore = score[i];
    }

    if (minScore < 0 || maxScore >= MAX) {
        findRelativeRanksHeap(score, n, outLabels);
        return;
    }

    int scoreToIdx[MAX];
    for (int i = 0; i <= maxScore; i++) {
        scoreToIdx[i] = -1;
    }
    for (int i = 0; i < n; i++) {
        scoreToIdx[score[i]] = i;
    }

    int rank = 1;
    for (int s = maxScore; s >= 0; s--) {
        if (scoreToIdx[s] != -1) {
            writeRankLabel(rank, outLabels[scoreToIdx[s]]);
            rank++;
        }
    }
}

bool strEquals(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

void printLabels(char labels[MAX][20], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << "\"" << labels[i] << "\"";
    }
    cout << "]";
}

int verifyCase(int score[], int n) {
    char resHeap[MAX][20];
    char resBucket[MAX][20];
    findRelativeRanksHeap(score, n, resHeap);
    findRelativeRanksBucket(score, n, resBucket);

    cout << "\n  Heap  : ";
    printLabels(resHeap, n);
    cout << "\n  Bucket: ";
    printLabels(resBucket, n);
    cout << "\n";

    for (int i = 0; i < n; i++) {
        if (!strEquals(resHeap[i], resBucket[i])) {
            cout << "  MISMATCH at index " << i << "\n";
            return 1;
        }
    }
    return 0;
}

int main() {
    int failures = 0;

    int t1[] = {5, 4, 3, 2, 1};
    cout << "Test 1 (Descending 1..5)";
    failures += verifyCase(t1, 5);

    int t2[] = {10, 3, 8, 9, 4};
    cout << "Test 2 (Unsorted 5 Athletes)";
    failures += verifyCase(t2, 5);

    int t3[] = {42};
    cout << "Test 3 (Single Athlete)";
    failures += verifyCase(t3, 1);

    int t4[] = {0, 100, 50};
    cout << "Test 4 (Includes Zero Score)";
    failures += verifyCase(t4, 3);

    return failures == 0 ? 0 : 1;
}
