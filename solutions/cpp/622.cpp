// 622. Design Circular Queue
#include "common.h"

class MyCircularQueue {
private:
    vector<int> data;   // 定长数组
    int cap;            // 容量 k
    int sz;             // 当前元素个数
    int head;           // 队头下标
public:
    // 初始化循环队列，大小为 k
    MyCircularQueue(int k) : data(k > 0 ? k : 1, 0), cap(k), sz(0), head(0) {}

    // 向队尾插入一个元素，队列满则返回 false
    bool enQueue(int value) {
        if (sz < cap) {
            int tail = (head + sz) % cap;
            data[tail] = value;
            sz++;
            return true;
        }
        return false;
    }

    // 从队头删除一个元素，队列空则返回 false
    bool deQueue() {
        if (sz > 0) {
            head = (head + 1) % cap;
            sz--;
            return true;
        }
        return false;
    }

    // 队头元素，空则 -1
    int Front() {
        if (isEmpty()) return -1;
        return data[head];
    }

    // 队尾元素，空则 -1
    int Rear() {
        if (isEmpty()) return -1;
        return data[(head + sz - 1) % cap];
    }

    bool isEmpty() { return sz == 0; }

    bool isFull() { return sz == cap; }
};
