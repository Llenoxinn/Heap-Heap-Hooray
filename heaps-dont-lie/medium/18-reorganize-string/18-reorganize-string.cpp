#include <iostream>
#include <string>
#include <vector>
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
    vector<CharFreq> items;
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
        items.push_back({0, '\0'}); // 1-indexed sentinel
        size = 0;
    }

    void insert(CharFreq x) {
        size++;
        if (size < (int)items.size()) {
            items[size] = x;
        } else {
            items.push_back(x);
        }
        heapifyUp(size);
    }

    CharFreq extractMax() {
        if (size == 0) {
            return {0, '\0'};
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

// Approach 1: MaxHeap + 1-Step Holdback — O(n log 26) time, O(1) auxiliary space
string reorganizeStringHeap(string s) {
    int n = (int)s.size();
    if (n == 0) return "";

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
            heap.insert({freq[i], (char)('a' + i)});
        }
    }

    string res = "";
    CharFreq prev = {0, '\0'};

    while (!heap.isEmpty()) {
        CharFreq curr = heap.extractMax();
        res += curr.ch;
        if (prev.count > 0) {
            heap.insert(prev);
        }
        prev = {curr.count - 1, curr.ch};
    }

    if ((int)res.size() != n) {
        return "";
    }
    return res;
}

// Approach 2: Even/Odd Index Interleaving — O(n) time, O(1) auxiliary space
string reorganizeStringInterleave(string s) {
    int n = (int)s.size();
    if (n == 0) return "";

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
        return "";
    }

    string res(n, ' ');
    int writeIdx = 0;

    while (freq[maxIdx] > 0) {
        res[writeIdx] = (char)('a' + maxIdx);
        writeIdx += 2;
        freq[maxIdx]--;
    }

    for (int c = 0; c < 26; c++) {
        while (freq[c] > 0) {
            if (writeIdx >= n) {
                writeIdx = 1;
            }
            res[writeIdx] = (char)('a' + c);
            writeIdx += 2;
            freq[c]--;
        }
    }

    return res;
}

bool isValidReorg(string orig, string out) {
    if (out.size() != orig.size()) {
        return false;
    }
    int freq[26];
    for (int i = 0; i < 26; i++) {
        freq[i] = 0;
    }
    for (int i = 0; i < (int)orig.size(); i++) {
        freq[orig[i] - 'a']++;
        freq[out[i] - 'a']--;
    }
    for (int i = 0; i < 26; i++) {
        if (freq[i] != 0) return false;
    }
    for (int i = 1; i < (int)out.size(); i++) {
        if (out[i] == out[i - 1]) return false;
    }
    return true;
}

int runTest(string label, string s, bool expectPossible) {
    string resHeap = reorganizeStringHeap(s);
    string resInter = reorganizeStringInterleave(s);

    cout << label << " (\"" << s << "\") -> Heap: \"" << resHeap
         << "\", Interleave: \"" << resInter << "\"\n";

    if (!expectPossible) {
        if (resHeap != "" || resInter != "") {
            cout << "  FAIL: expected impossible\n";
            return 1;
        }
        return 0;
    }

    if (!isValidReorg(s, resHeap) || !isValidReorg(s, resInter)) {
        cout << "  FAIL: invalid reorganization\n";
        return 1;
    }
    return 0;
}

int main() {
    int failures = 0;
    failures += runTest("Test 1 (LC Example 1)", "aab", true);
    failures += runTest("Test 2 (LC Example 2 - Impossible)", "aaab", false);
    failures += runTest("Test 3 (Mixed Frequencies)", "vvvlo", true);
    failures += runTest("Test 4 (Balanced Multi-Char)", "aaabbbccc", true);
    failures += runTest("Test 5 (Single Char)", "z", true);

    return failures == 0 ? 0 : 1;
}
