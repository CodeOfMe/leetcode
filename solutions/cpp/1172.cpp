// 1172. Dinner Plate Stacks
#include "common.h"
#include <queue>
class DinnerPlates {
public:
    int c;
    vector<vector<int>> stacks;
    // l: 可 push 的栈索引的最小堆；r: 可 pop 的最大索引，存负值做最小堆模拟
    priority_queue<int, vector<int>, greater<int>> l;
    priority_queue<int, vector<int>, greater<int>> r; // 存 -index
    DinnerPlates(int capacity) : c(capacity) {}

    void push(int val) {
        if (l.empty()) {
            // 清掉 r 顶部的空栈
            while (!r.empty() && stacks[-r.top()].empty()) r.pop();
            int i = r.empty() ? 0 : -r.top() + 1;
            stacks.push_back(vector<int>{val});
            r.push(-i);
            // 当前栈未满则记为可 push
            if ((int)stacks[i].size() < c) l.push(i);
        } else {
            int i = l.top();
            if (stacks[i].empty()) r.push(-i); // 该栈之前为空，现在可 pop
            stacks[i].push_back(val);
            if ((int)stacks[i].size() == c) l.pop(); // 满了，移出可 push
        }
    }

    int popAtStack(int index) {
        if (index < (int)stacks.size() && !stacks[index].empty()) {
            int ret = stacks[index].back();
            stacks[index].pop_back();
            // 从满变不满，重新可 push
            if ((int)stacks[index].size() == c - 1) l.push(index);
            return ret;
        }
        return -1;
    }

    int pop() {
        while (!r.empty() && stacks[-r.top()].empty()) r.pop();
        return r.empty() ? -1 : popAtStack(-r.top());
    }
};
