// 282. Expression Add Operators
#include "common.h"
class Solution {
public:
    vector<string> addOperators(string num, int target) {
        // 每个表达式串 s 唯一确定 (val,cur,coeff)，从同一前缀扩展的子串互不相同，
        // 用 set<tuple> 忠实还原 Python 的状态集合去重。逐字符 BFS，最终取 val==target。
        using State = tuple<string, long long, long long, long long>;  // (s, val, cur, coeff)
        set<State> q{{string(), 0, 0, 1}};
        for (int i = 0; i < (int)num.size(); i++) {
            int c = num[i] - '0';
            set<State> newQ;
            for (auto& [s, val, cur, coeff] : q) {
                if (i) {  // 非首字符
                    newQ.insert({s + "+" + num[i], val + c, c, 1});
                    newQ.insert({s + "-" + num[i], val - c, c, -1});
                    newQ.insert({s + "*" + num[i], val + cur * coeff * (c - 1), c, cur * coeff});
                }
                // 处理前导零
                if (!s.empty() && s.back() == '0' && cur == 0) continue;
                long long pre = cur;
                long long nc = cur * 10 + c;
                newQ.insert({s + num[i], val + coeff * (nc - pre), nc, coeff});
            }
            q = std::move(newQ);
        }
        vector<string> res;
        for (auto& [s, val, cur, coeff] : q)
            if (val == (long long)target) res.push_back(s);
        return res;
    }
};
