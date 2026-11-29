// 1096. 花括号展开 II
#include "common.h"
class Solution {
public:
    vector<string> braceExpansionII(string expression) {
        // 初始化栈和结果集、当前集合
        vector<vector<string>> stack;
        vector<string> res, cur;

        for (int i = 0; i < (int)expression.size(); i++) {
            char v = expression[i];

            if ((v >= 'a' && v <= 'z') || (v >= 'A' && v <= 'Z')) {
                // 当前字符为字母时，将当前字符加入所有已有子集
                vector<string> nxt;
                if (cur.empty()) {
                    nxt.push_back(string(1, v));
                } else {
                    for (auto &c : cur) nxt.push_back(c + v);
                }
                cur = nxt;
            } else if (v == '{') {
                // 左括号出现时，压入结果和当前集合到栈中，并初始化新集合
                stack.push_back(res);
                stack.push_back(cur);
                res.clear();
                cur.clear();
            } else if (v == '}') {
                // 右括号出现时，弹出上一个集合和结果集，拼接当前子集后再次放入结果集中
                vector<string> pre = stack.back(); stack.pop_back();
                vector<string> preRes = stack.back(); stack.pop_back();
                vector<string> items = res;
                for (auto &c : cur) items.push_back(c);
                vector<string> nxt;
                for (auto &c : items) {
                    if (pre.empty()) {
                        nxt.push_back(c);
                    } else {
                        for (auto &p : pre) nxt.push_back(p + c);
                    }
                }
                cur = nxt;
                res = preRes;
            } else if (v == ',') {
                // 逗号出现时，将当前集合加入结果集并清空当前集合
                for (auto &c : cur) res.push_back(c);
                cur.clear();
            }
        }

        for (auto &c : cur) res.push_back(c);
        sort(res.begin(), res.end());
        res.erase(unique(res.begin(), res.end()), res.end());
        return res;
    }
};
