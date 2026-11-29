// 844. Backspace String Compare
#include "common.h"

class Solution {
    // 辅助函数：构建新字符串，忽略删除标记 '#'
    string construct(const string& s) {
        string new_s;
        for (char c : s) {
            if (c == '#' && !new_s.empty()) {
                new_s.pop_back();   // 退格
            } else if (c != '#') {
                new_s.push_back(c); // 普通字符入栈
            }
        }
        return new_s;
    }
public:
    // 比较两个字符串在执行删除操作后是否相等
    bool backspaceCompare(string S, string T) {
        return construct(S) == construct(T);
    }
};
