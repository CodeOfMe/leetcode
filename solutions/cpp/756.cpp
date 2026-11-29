// 756. Pyramid Transition Matrix
#include "common.h"
class Solution {
    // 忠实还原 Python 的 DFS：r 是当前行，q 是正在构建的下一行，i 是当前索引。
    unordered_set<string> allowed;
    static constexpr const char* CHARS = "ABCDEFG";

    bool dfs(const string& r, const string& q, int i) {
        int lenr = (int)r.size();
        if (lenr == 1) return true; // 当前行长度为 1，金字塔构建成功
        for (int ci = 0; ci < 7; ci++) {
            char c = CHARS[ci];
            // 组合 r[i:i+2] + c（r[i:i+2] 越界时取剩余字符）
            string combo = r.substr(i, min(2, lenr - i)) + c;
            if (allowed.count(combo)) {
                string qc = q + c;
                bool branch = false;
                if (i == lenr - 2) {                 // 最后一对：尝试用下一行 q+c 递归
                    if (dfs(qc, "", 0)) branch = true;
                }
                if (!branch && dfs(r, qc, i + 1)) branch = true; // 否则推进 i
                if (branch) return true;
            }
        }
        return false;
    }
public:
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        this->allowed = unordered_set<string>(allowed.begin(), allowed.end());
        return dfs(bottom, "", 0);
    }
};
