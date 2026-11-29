// 641. Design Circular Deque
#include "common.h"

// 用循环数组实现双端队列：head 指向队首，cnt 记录当前元素个数
class MyCircularDeque {
    vector<int> arr;
    int k, head, cnt;
public:
    MyCircularDeque(int k) : arr(k), k(k), head(0), cnt(0) {}

    bool insertFront(int value) {
        if (cnt == k) return false;
        head = (head - 1 + k) % k;
        arr[head] = value;
        cnt++;
        return true;
    }

    bool insertLast(int value) {
        if (cnt == k) return false;
        arr[(head + cnt) % k] = value;
        cnt++;
        return true;
    }

    bool deleteFront() {
        if (cnt == 0) return false;
        head = (head + 1) % k;
        cnt--;
        return true;
    }

    bool deleteLast() {
        if (cnt == 0) return false;
        cnt--;
        return true;
    }

    int getFront() {
        if (cnt == 0) return -1;
        return arr[head];
    }

    int getRear() {
        if (cnt == 0) return -1;
        return arr[(head + cnt - 1) % k];
    }

    bool isEmpty() { return cnt == 0; }

    bool isFull() { return cnt == k; }
};
