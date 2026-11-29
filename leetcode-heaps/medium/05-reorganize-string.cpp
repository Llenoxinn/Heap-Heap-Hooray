#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct CharFreq {
    char ch;
    int freq;
};

class MaxHeap {
private:
    vector<CharFreq> items;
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
        items.push_back({'a', 0});
        size = 0;
    }

    void insert(CharFreq cf) {
        if (size + 1 < (int)items.size()) {
            items[++size] = cf;
        } else {
            items.push_back(cf);
            size++;
        }
        heapifyUp(size);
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

string reorganizeString(string s) {
    int count[26];
    for (int i = 0; i < 26; i++) count[i] = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        count[s[i] - 'a']++;
    }

    MaxHeap heap;
    for (int i = 0; i < 26; i++) {
        if (count[i] > 0) {
            heap.insert({(char)('a' + i), count[i]});
        }
    }

    string res = "";
    CharFreq prev = {'#', 0};

    while (!heap.isEmpty()) {
        CharFreq cur = heap.extractMax();
        res.push_back(cur.ch);
        cur.freq--;

        if (prev.freq > 0) {
            heap.insert(prev);
        }
        prev = cur;
    }

    if ((int)res.size() != (int)s.size()) return "";
    return res;
}

int main() {
    cout << "Test 1 (\"aab\")  -> \"" << reorganizeString("aab") << "\"\n";
    cout << "Test 2 (\"aaab\") -> \"" << reorganizeString("aaab") << "\"\n";
    cout << "Test 3 (\"vvvlo\") -> \"" << reorganizeString("vvvlo") << "\"\n";
    return 0;
}
