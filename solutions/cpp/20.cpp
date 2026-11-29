// 20. Valid Parentheses
#include "common.h"
class Solution {
public:
    // 用栈：左括号入栈，右括号检查栈顶是否匹配（等价 lefts.index(popped) != rights.index(c)）
    bool isValid(string s) {
        string lefts = "([{", rights = ")]}";
        stack<char> st;
        for (char c : s) {
            size_t li = lefts.find(c);
            if (li != string::npos) { st.push(c); continue; }
            size_t ri = rights.find(c);
            if (st.empty()) return false;
            char p = st.top(); st.pop();
            if (lefts.find(p) != ri) return false;
        }
        return st.empty();
    }
};
