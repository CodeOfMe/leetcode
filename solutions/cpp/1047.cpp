// 1047. Remove All Adjacent Duplicates In String
#include "common.h"

class Solution {
public:
    // 用 S 自身当栈，原地去重相邻重复字符
    string removeDuplicates(string S) {
        string stack;
        for (char s : S) {
            if (!stack.empty() && stack.back() == s) stack.pop_back();
            else stack.push_back(s);
        }
        return stack;
    }
};
