#include <iostream>
#include <string>
#include "../heap_adt.hpp"
using namespace std;

struct CharFreq {
    int count;
    char ch;
};

struct CharFreqMaxCmp {
    bool isHigherPriority(CharFreq a, CharFreq b) {
        if (a.count != b.count) {
            return a.count > b.count;
        }
        return a.ch < b.ch;
    }
};

// Black-box HeapADT consumer: uses ONLY push, pop, isEmpty
template <typename MaxHeapADT>
string reorganizeString(string s) {
    int n = (int)s.size();
    if (n == 0) return "";

    int freq[26];
    for (int i = 0; i < 26; i++) {
        freq[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
    }

    MaxHeapADT heap;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            heap.push({freq[i], (char)('a' + i)});
        }
    }

    string res = "";
    CharFreq prev = {0, '\0'};
    while (!heap.isEmpty()) {
        CharFreq curr = heap.pop();
        res += curr.ch;
        if (prev.count > 0) {
            heap.push(prev);
        }
        prev = {curr.count - 1, curr.ch};
    }

    if ((int)res.size() != n) {
        return "";
    }
    return res;
}

bool isValidReorg(string orig, string out) {
    if (out.size() != orig.size()) return false;
    int freq[26];
    for (int i = 0; i < 26; i++) freq[i] = 0;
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
    string resBinary = reorganizeString<BinaryHeap<CharFreq, CharFreqMaxCmp>>(s);
    string resDary = reorganizeString<DaryHeap<CharFreq, CharFreqMaxCmp>>(s);

    cout << label << " (\"" << s << "\") -> BinaryHeap: \"" << resBinary
         << "\", DaryHeap: \"" << resDary << "\"\n";

    if (!expectPossible) {
        if (resBinary != "" || resDary != "") {
            cout << "  FAIL: expected empty string\n";
            return 1;
        }
        return 0;
    }

    if (!isValidReorg(s, resBinary) || !isValidReorg(s, resDary)) {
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
