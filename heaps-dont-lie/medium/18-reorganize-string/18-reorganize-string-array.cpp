#include <iostream>
#define MAX 1024
using namespace std;

struct CharFreq {
    int count;
    char ch;
};

bool hasHigherPriority(CharFreq a, CharFreq b) {
    if (a.count != b.count) {
        return a.count > b.count;
    }
    return a.ch < b.ch;
}

class MaxHeap {
private:
    CharFreq items[64];
    int size;

    void heapifyUp(int curr) {
        CharFreq x = items[curr];
        while (curr / 2 > 0 && hasHigherPriority(x, items[curr / 2])) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void maxHeapify(int curr) {
        CharFreq x = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && hasHigherPriority(items[child + 1], items[child])) {
                child++;
            }
            if (hasHigherPriority(items[child], x)) {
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

    bool insert(CharFreq x) {
        if (size >= 63) {
            return false;
        }
        items[++size] = x;
        heapifyUp(size);
        return true;
    }

    CharFreq extractMax() {
        if (size == 0) {
            CharFreq empty = {0, '\0'};
            return empty;
        }
        CharFreq topVal = items[1];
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

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

// Approach 1: Raw-Array MaxHeap + 1-Step Holdback — O(n log 26) time, O(1) aux space
void reorganizeStringHeap(char s[], char out[]) {
    int n = strLen(s);
    if (n == 0) {
        out[0] = '\0';
        return;
    }

    int freq[26];
    for (int i = 0; i < 26; i++) {
        freq[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
    }

    MaxHeap heap;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            CharFreq entry = {freq[i], (char)('a' + i)};
            heap.insert(entry);
        }
    }

    int len = 0;
    CharFreq prev = {0, '\0'};
    while (!heap.isEmpty()) {
        CharFreq curr = heap.extractMax();
        out[len++] = curr.ch;
        if (prev.count > 0) {
            heap.insert(prev);
        }
        prev.count = curr.count - 1;
        prev.ch = curr.ch;
    }

    if (len != n) {
        out[0] = '\0';
    } else {
        out[len] = '\0';
    }
}

// Approach 2: Even/Odd Index Interleaving — O(n) time, O(1) aux space
void reorganizeStringInterleave(char s[], char out[]) {
    int n = strLen(s);
    if (n == 0) {
        out[0] = '\0';
        return;
    }

    int freq[26];
    for (int i = 0; i < 26; i++) {
        freq[i] = 0;
    }
    int maxFreq = 0;
    int maxIdx = 0;
    for (int i = 0; i < n; i++) {
        int idx = s[i] - 'a';
        freq[idx]++;
        if (freq[idx] > maxFreq) {
            maxFreq = freq[idx];
            maxIdx = idx;
        }
    }

    if (maxFreq > (n + 1) / 2) {
        out[0] = '\0';
        return;
    }

    int writeIdx = 0;
    while (freq[maxIdx] > 0) {
        out[writeIdx] = (char)('a' + maxIdx);
        writeIdx += 2;
        freq[maxIdx]--;
    }

    for (int c = 0; c < 26; c++) {
        while (freq[c] > 0) {
            if (writeIdx >= n) {
                writeIdx = 1;
            }
            out[writeIdx] = (char)('a' + c);
            writeIdx += 2;
            freq[c]--;
        }
    }
    out[n] = '\0';
}

bool isValidReorg(char orig[], char out[]) {
    int nOrig = strLen(orig);
    int nOut = strLen(out);
    if (nOrig != nOut) return false;

    int freq[26];
    for (int i = 0; i < 26; i++) {
        freq[i] = 0;
    }
    for (int i = 0; i < nOrig; i++) {
        freq[orig[i] - 'a']++;
        freq[out[i] - 'a']--;
    }
    for (int i = 0; i < 26; i++) {
        if (freq[i] != 0) return false;
    }
    for (int i = 1; i < nOut; i++) {
        if (out[i] == out[i - 1]) return false;
    }
    return true;
}

int verifyCase(char s[], bool expectPossible) {
    char resHeap[MAX];
    char resInter[MAX];
    reorganizeStringHeap(s, resHeap);
    reorganizeStringInterleave(s, resInter);

    cout << " (\"" << s << "\") -> Heap: \"" << resHeap
         << "\", Interleave: \"" << resInter << "\"\n";

    if (!expectPossible) {
        return (strLen(resHeap) == 0 && strLen(resInter) == 0) ? 0 : 1;
    }
    return (isValidReorg(s, resHeap) && isValidReorg(s, resInter)) ? 0 : 1;
}

int main() {
    int failures = 0;

    char s1[] = "aab";
    cout << "Test 1 (LC Example 1)";
    failures += verifyCase(s1, true);

    char s2[] = "aaab";
    cout << "Test 2 (LC Example 2 - Impossible)";
    failures += verifyCase(s2, false);

    char s3[] = "vvvlo";
    cout << "Test 3 (Mixed Frequencies)";
    failures += verifyCase(s3, true);

    char s4[] = "aaabbbccc";
    cout << "Test 4 (Balanced Multi-Char)";
    failures += verifyCase(s4, true);

    char s5[] = "z";
    cout << "Test 5 (Single Char)";
    failures += verifyCase(s5, true);

    return failures == 0 ? 0 : 1;
}
