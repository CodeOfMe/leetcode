// 301. Remove Invalid Parentheses
#include "common.h"
class Solution {
public:
    // 与 Python 一致：用集合逐字符扩展并去重状态。
    // 状态 (构造串 st, 待删左 l, 待删右 r, 当前左括号数 lCur, 当前右括号 rCur)。
    // 同层中 l/r/lCur/rCur 都完全由结果串 st 决定，故按 st 字符串去重等价于按整个元组去重。
    vector<string> removeInvalidParentheses(string s) {
        struct State { string st; int l, r, lCur, rCur; };
        int l = 0, r = 0;
        for (char c : s) {
            if (c != '(' && c != ')') continue;
            if (c == '(') l++;
            else if (l) l--;
            else r++;
        }
        vector<State> q = {{"", l, r, 0, 0}};
        for (char c : s) {
            unordered_set<string> seen;
            vector<State> nxt;
            auto add = [&](string st, int l, int r, int lCur, int rCur) {
                if (seen.insert(st).second) nxt.push_back({st, l, r, lCur, rCur});
            };
            for (auto& cur : q) {
                if (c == '(') {
                    add(cur.st + c, cur.l, cur.r, cur.lCur + 1, cur.rCur);
                    if (cur.l) add(cur.st, cur.l - 1, cur.r, cur.lCur, cur.rCur);
                } else if (c == ')') {
                    if (cur.lCur) add(cur.st + c, cur.l, cur.r, cur.lCur - 1, cur.rCur);
                    else add(cur.st + c, cur.l, cur.r, cur.lCur, cur.rCur + 1);
                    if (cur.r) add(cur.st, cur.l, cur.r - 1, cur.lCur, cur.rCur);
                } else {
                    add(cur.st + c, cur.l, cur.r, cur.lCur, cur.rCur);
                }
            }
            q = move(nxt);
        }
        unordered_set<string> ans;
        for (auto& st : q)
            if (st.l == 0 && st.r == 0 && st.lCur == 0 && st.rCur == 0)
                ans.insert(st.st);
        return vector<string>(ans.begin(), ans.end());
    }
};
