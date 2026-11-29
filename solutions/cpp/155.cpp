// 155. Min Stack
#include "common.h"

class MinStack {
public:
    // 每个元素同时记录当前栈内最小值
    vector<pair<int, int>> data;

    void push(int x) {
        if (data.empty() || x < data.back().second) {
            data.push_back({x, x});
        } else {
            data.push_back({x, data.back().second});
        }
    }

    void pop() {
        data.pop_back();
    }

    int top() {
        return data.back().first;
    }

    int getMin() {
        return data.back().second;
    }
};
