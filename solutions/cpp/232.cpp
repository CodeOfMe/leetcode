// 232. Implement Queue using Stacks
#include "common.h"

class MyQueue {
public:
    // 用动态数组当存储，队首在前，忠实还原 Python 里 append / pop(0) 的语义
    vector<int> data;
    int head = 0;

    // 将元素 x 添加到队列末尾
    void push(int x) {
        data.push_back(x);
    }

    // 移除并返回队列前端的元素
    int pop() {
        int front = data[head];
        head++;
        return front;
    }

    // 返回队列前端的元素，不移除它
    int peek() {
        return data[head];
    }

    // 检查队列是否为空
    bool empty() {
        return head == (int)data.size();
    }
};
