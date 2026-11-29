// 1021. Remove Outermost Parentheses
#include "common.h"
class Solution {
public:
    // 逐字符扫描，左右括号数相等得到一个原子，去掉其最外层括号
    string removeOuterParentheses(string S) {
        int l = 0, r = 0;
        string res, cur;
        for (char s : S) {
            cur += s;
            if (s == '(') l += 1;
            else if (s == ')') r += 1;
            if (l == r) {
                res += cur.substr(1, cur.size() - 2); // cur[1:-1]
                cur.clear();
            }
        }
        return res;
    }
};
