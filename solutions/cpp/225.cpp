// 225. Implement Stack using Queues
#include "common.h"

class MyStack {
public:
    // 用动态数组当栈存储，栈顶在末尾，忠实还原 Python 里 append / pop 的语义
    vector<int> data;

    // 将元素 x 压入栈顶
    void push(int x) {
        data.push_back(x);
    }

    // 移除并返回栈顶元素
    int pop() {
        int x = data.back();
        data.pop_back();
        return x;
    }

    // 返回栈顶元素，不移除
    int top() {
        return data.back();
    }

    // 判断栈是否为空
    bool empty() {
        return data.empty();
    }
};
