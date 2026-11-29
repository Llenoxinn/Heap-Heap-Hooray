#include <iostream>
#define MAX 64
using namespace std;

struct CharFreq {
    char ch;
    int freq;
};

class MaxHeap {
private:
    CharFreq items[MAX];
    int size;

    void heapifyUp(int curr) {
        CharFreq x = items[curr];
        while (curr / 2 > 0 && x.freq > items[curr / 2].freq) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void maxHeapify(int curr) {
        CharFreq x = items[curr];
        while (curr * 2 <= size) {
            int largest = curr * 2;
            if (largest + 1 <= size && items[largest + 1].freq > items[largest].freq) {
                largest++;
            }
            if (items[largest].freq > x.freq) {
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

    bool insert(CharFreq cf) {
        if (size < MAX - 1) {
            items[++size] = cf;
            heapifyUp(size);
            return true;
        }
        return false;
    }

    CharFreq extractMax() {
        CharFreq top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) maxHeapify(1);
        return top;
    }

    bool isEmpty() {
        return size == 0;
    }
};

int strLen(char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

bool reorganizeString(char s[], char out[]) {
    int n = strLen(s);
    int count[26];
    for (int i = 0; i < 26; i++) count[i] = 0;
    for (int i = 0; i < n; i++) {
        count[s[i] - 'a']++;
    }

    MaxHeap heap;
    for (int i = 0; i < 26; i++) {
        if (count[i] > 0) {
            heap.insert({(char)('a' + i), count[i]});
        }
    }

    int outLen = 0;
    CharFreq prev = {'#', 0};

    while (!heap.isEmpty()) {
        CharFreq cur = heap.extractMax();
        out[outLen++] = cur.ch;
        cur.freq--;

        if (prev.freq > 0) {
            heap.insert(prev);
        }
        prev = cur;
    }

    if (outLen != n) {
        out[0] = '\0';
        return false;
    }
    out[outLen] = '\0';
    return true;
}

int main() {
    char s1[] = "aab";
    char s2[] = "aaab";
    char s3[] = "vvvlo";
    char out[MAX];

    reorganizeString(s1, out);
    cout << "Test 1 (\"aab\")  -> \"" << out << "\"\n";

    reorganizeString(s2, out);
    cout << "Test 2 (\"aaab\") -> \"" << out << "\"\n";

    reorganizeString(s3, out);
    cout << "Test 3 (\"vvvlo\") -> \"" << out << "\"\n";

    return 0;
}
