// 1111. 有效括号的嵌套深度
#include "common.h"
class Solution {
public:
    // 处理括号序列并计算深度划分：返回每个括号分配到 A(0) 还是 B(1)
    vector<int> maxDepthAfterSplit(string seq) {
        vector<int> stack;        // 使用栈来跟踪左括号的位置
        vector<int> res(seq.size(), 0);  // 初始化结果列表，长度与输入相同

        for (int i = 0; i < (int)seq.size(); i++) {
            char c = seq[i];
            if (c == '(') {
                // 遇到左括号时，将其索引压入栈中，并用正负值交替标记
                stack.push_back(stack.empty() || stack.back() < 0 ? i : -i);
            } else {
                // 遇到右括号时，弹出对应的左括号索引
                int ind = stack.back();
                stack.pop_back();
                if (ind >= 0) {
                    // 如果索引为正数，则表示之前也是左括号，分配给另一个字符串
                    res[i] = res[ind] = 1;
                }
            }
        }

        return res;  // 返回结果列表，表示每个字符的归属
    }
};
