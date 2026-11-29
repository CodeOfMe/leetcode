// 1209. Remove All Adjacent Duplicates in String II
#include "common.h"
class Solution {
public:
    // 栈记录 (字符, 连续次数)；达到 k 次则弹出
    string removeDuplicates(string s, int k) {
        vector<pair<char, int>> stack;
        for (char c : s) {
            if (stack.empty() || stack.back().first != c)
                stack.push_back({c, 1});
            else
                stack.back().second++;
            if (!stack.empty() && stack.back().second == k)
                stack.pop_back(); // 达到 k 次，弹出
        }
        string res;
        for (auto& [c, cnt] : stack) res += string(cnt, c);
        return res;
    }
};
