#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

struct FreqItem {
    int val;
    int freq;
};

class MinHeap {
private:
    vector<FreqItem> items;
    int size;

    void heapifyUp(int curr) {
        FreqItem x = items[curr];
        while (curr / 2 > 0 && x.freq < items[curr / 2].freq) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = x;
    }

    void minHeapify(int curr) {
        FreqItem x = items[curr];
        while (curr * 2 <= size) {
            int smallest = curr * 2;
            if (smallest + 1 <= size && items[smallest + 1].freq < items[smallest].freq) {
                smallest++;
            }
            if (items[smallest].freq < x.freq) {
                items[curr] = items[smallest];
                curr = smallest;
            } else {
                break;
            }
        }
        items[curr] = x;
    }

public:
    MinHeap() {
        items.push_back({0, 0});
        size = 0;
    }

    void insert(FreqItem item) {
        if (size + 1 < (int)items.size()) {
            items[++size] = item;
        } else {
            items.push_back(item);
            size++;
        }
        heapifyUp(size);
    }

    FreqItem extractMin() {
        FreqItem top = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) minHeapify(1);
        return top;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return size == 0;
    }
};

vector<int> topKFrequent(vector<int>& nums, int k) {
    unordered_map<int, int> counts;
    for (int i = 0; i < (int)nums.size(); i++) {
        counts[nums[i]]++;
    }

    MinHeap heap;
    for (unordered_map<int, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        heap.insert({it->first, it->second});
        if (heap.getSize() > k) {
            heap.extractMin();
        }
    }

    vector<int> result;
    while (!heap.isEmpty()) {
        result.push_back(heap.extractMin().val);
    }
    return result;
}

int main() {
    vector<int> nums = {1, 1, 1, 2, 2, 3};
    vector<int> ans = topKFrequent(nums, 2);

    cout << "Top 2 frequent: [";
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << ans[i];
        if (i + 1 < (int)ans.size()) cout << ", ";
    }
    cout << "]\n";

    return 0;
}
