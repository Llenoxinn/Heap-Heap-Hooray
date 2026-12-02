#ifndef HEAP_ADT_HPP
#define HEAP_ADT_HPP

#include <vector>

// Default priority comparators for HeapADT implementations
template <typename T>
struct MinCompare {
    bool isHigherPriority(T a, T b) {
        return a < b;
    }
};

template <typename T>
struct MaxCompare {
    bool isHigherPriority(T a, T b) {
        return a > b;
    }
};

// Implementation 1: 1-indexed 2-ary BinaryHeap backed by std::vector
// Index math: parent = curr / 2, left = curr * 2, right = curr * 2 + 1
template <typename T, typename Cmp = MinCompare<T>>
class BinaryHeap {
private:
    std::vector<T> items;
    int size;
    Cmp cmp;

    void siftUp(int curr) {
        T val = items[curr];
        while (curr / 2 > 0 && cmp.isHigherPriority(val, items[curr / 2])) {
            items[curr] = items[curr / 2];
            curr = curr / 2;
        }
        items[curr] = val;
    }

    void siftDown(int curr) {
        T val = items[curr];
        while (curr * 2 <= size) {
            int child = curr * 2;
            if (child + 1 <= size && cmp.isHigherPriority(items[child + 1], items[child])) {
                child++;
            }
            if (cmp.isHigherPriority(items[child], val)) {
                items[curr] = items[child];
                curr = child;
            } else {
                break;
            }
        }
        items[curr] = val;
    }

public:
    BinaryHeap() {
        items.push_back(T());
        size = 0;
    }

    void push(T val) {
        size++;
        if (size < (int)items.size()) {
            items[size] = val;
        } else {
            items.push_back(val);
        }
        siftUp(size);
    }

    T top() {
        if (size == 0) {
            return T();
        }
        return items[1];
    }

    T pop() {
        if (size == 0) {
            return T();
        }
        T topVal = items[1];
        items[1] = items[size];
        size--;
        if (size > 0) {
            siftDown(1);
        }
        return topVal;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return size == 0;
    }

    void clear() {
        items.clear();
        items.push_back(T());
        size = 0;
    }
};

// Implementation 2: 0-indexed 4-ary DaryHeap backed by std::vector
// Index math: parent = (curr - 1) / arity, children = curr * arity + 1 .. curr * arity + arity
template <typename T, typename Cmp = MinCompare<T>>
class DaryHeap {
private:
    std::vector<T> items;
    int size;
    int arity;
    Cmp cmp;

    void siftUp(int curr) {
        T val = items[curr];
        while (curr > 0) {
            int parent = (curr - 1) / arity;
            if (cmp.isHigherPriority(val, items[parent])) {
                items[curr] = items[parent];
                curr = parent;
            } else {
                break;
            }
        }
        items[curr] = val;
    }

    void siftDown(int curr) {
        T val = items[curr];
        while (curr * arity + 1 < size) {
            int firstChild = curr * arity + 1;
            int bestChild = firstChild;
            int lastChild = firstChild + arity;
            if (lastChild > size) {
                lastChild = size;
            }
            for (int c = firstChild + 1; c < lastChild; c++) {
                if (cmp.isHigherPriority(items[c], items[bestChild])) {
                    bestChild = c;
                }
            }
            if (cmp.isHigherPriority(items[bestChild], val)) {
                items[curr] = items[bestChild];
                curr = bestChild;
            } else {
                break;
            }
        }
        items[curr] = val;
    }

public:
    DaryHeap() {
        size = 0;
        arity = 4;
    }

    void push(T val) {
        if (size < (int)items.size()) {
            items[size] = val;
        } else {
            items.push_back(val);
        }
        size++;
        siftUp(size - 1);
    }

    T top() {
        if (size == 0) {
            return T();
        }
        return items[0];
    }

    T pop() {
        if (size == 0) {
            return T();
        }
        T topVal = items[0];
        size--;
        if (size > 0) {
            items[0] = items[size];
            siftDown(0);
        }
        return topVal;
    }

    int getSize() {
        return size;
    }

    bool isEmpty() {
        return size == 0;
    }

    void clear() {
        items.clear();
        size = 0;
    }
};

template <typename T>
using BinaryMinHeap = BinaryHeap<T, MinCompare<T>>;

template <typename T>
using BinaryMaxHeap = BinaryHeap<T, MaxCompare<T>>;

template <typename T>
using DaryMinHeap = DaryHeap<T, MinCompare<T>>;

template <typename T>
using DaryMaxHeap = DaryHeap<T, MaxCompare<T>>;

#endif
