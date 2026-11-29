// 895. Maximum Frequency Stack
#include "common.h"
class FreqStack {
public:
    unordered_map<int, int> freq;            // 每个元素的当前频率
    unordered_map<int, vector<int>> stacks;  // 按频率分组的栈
    int maxFreq = 0;

    FreqStack() {}

    void push(int x) {
        freq[x] += 1;                        // freq[x] += 1
        maxFreq = max(maxFreq, freq[x]);     // 更新最大频率
        stacks[freq[x]].push_back(x);        // 压入对应频率栈
    }

    int pop() {
        int num = stacks[maxFreq].back();    // 弹出最大频率栈顶
        stacks[maxFreq].pop_back();
        freq[num] -= 1;
        if (stacks[maxFreq].empty()) maxFreq -= 1;   // 该频率栈空则降频
        return num;
    }
};
