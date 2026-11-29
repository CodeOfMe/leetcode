// 93. Restore IP Addresses
#include "common.h"
class Solution {
    // 状态：当前段数值 cur，已构造的字符串 st
    struct State { int cur; string st; };
public:
    // 恢复给定数字串为所有可能的有效 IP 地址
    vector<string> restoreIpAddresses(string s) {
        vector<string> res;
        int n = (int)s.size();
        if (n > 12 || n < 4) return res;

        // 逐位扩展状态：当前段继续追加数字，或在段前加 '.' 另起一段
        vector<State> bfs = {{0, ""}};

        for (int idx = 0; idx < n; idx++) {
            int c = s[idx] - '0';
            vector<State> next;
            for (auto& st : bfs) {
                int cur = st.cur;
                string path = st.st;
                int len = (int)path.size();

                // 不加点：当前段数值追加一位（需 <=255，且不能出现前导 0）
                // 对应 Python: cur*10+c <= 255 and (st[-1:] != '0' or cur)
                bool prevCharZero = (len > 0 && path[len - 1] == '0');
                if (cur * 10 + c <= 255 && !(prevCharZero && cur == 0))
                    next.push_back({cur * 10 + c, path + s[idx]});

                // 加点：另起新段（需路径已非空）
                if (len > 0)
                    next.push_back({c, path + "." + s[idx]});
            }
            bfs = next;
        }

        // 过滤出恰好含 3 个点（共 4 段）的候选
        for (auto& st : bfs)
            if (count(st.st.begin(), st.st.end(), '.') == 3)
                res.push_back(st.st);
        return res;
    }
};
