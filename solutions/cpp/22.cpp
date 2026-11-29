// 22. Generate Parentheses
#include "common.h"
class Solution {
public:
    // 逐层展开 (l, r, s)，每步能加左括号(l+1<=n)或右括号(l>r)。忠实还原 Python 的 BFS。
    vector<string> generateParenthesis(int n) {
        vector<tuple<int, int, string>> bfs = {{0, 0, ""}};
        for (int c = 0; c < 2 * n; c++) {
            vector<tuple<int, int, string>> nxt;
            for (auto& [l, r, s] : bfs) {
                if (l + 1 <= n) nxt.push_back({l + 1, r, s + "("});
                if (l - r) nxt.push_back({l, r + 1, s + ")"});
            }
            bfs = nxt;
        }
        vector<string> res;
        for (auto& [l, r, s] : bfs) res.push_back(s);
        return res;
    }
};
