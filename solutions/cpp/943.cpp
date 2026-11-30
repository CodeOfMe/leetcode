// 943. Find the Shortest Superstring
#include "common.h"
class Solution {
public:
    // 将两个字符串合并，返回最大前缀重叠长度（b 的前缀落在 a 的后缀上）
    static int overlap(const string& a, const string& b) {
        for (int i = (int)b.size(); i > 0; i--)
            if (a.size() >= (size_t)i && a.compare(a.size() - i, i, b, 0, i) == 0)
                return i;
        return 0;
    }

    void dfs(int i, const string& sup, int st) {
        int n = (int)U.size();
        // 上界剪枝：把剩余串直接拼接
        string tail;
        for (int j = 0; j < n; j++) if (st & (1 << j)) tail += U[j];
        if ((int)(sup + tail).size() < (int)res.size()) res = sup + tail;

        if (st == 0) return;
        bool hasFollow = false;
        for (int j = 0; j < n; j++)
            if ((st & (1 << j)) && succMask[i] & (1 << j)) { hasFollow = true; break; }
        if (i >= 0 && hasFollow) {
            // 沿着最大重叠的后继继续延伸
            for (int j = 0; j < n; j++)
                if ((st & (1 << j)) && (succMask[i] & (1 << j)))
                    dfs(j, sup + U[j].substr(ov[i][j]), st & ~(1 << j));
        } else {
            // 开启一条新链：先放 nex，再接上它的最佳后继
            for (int nex = 0; nex < n; nex++) if (st & (1 << nex)) {
                for (int j = 0; j < n; j++)
                    if ((st & (1 << j)) && j != nex && (succMask[nex] & (1 << j)))
                        dfs(j, sup + U[nex] + U[j].substr(ov[nex][j]),
                            st & ~((1 << nex) | (1 << j)));
            }
        }
    }

    string shortestSuperstring(vector<string>& A) {
        // 去重，等价 Python 的 set(A)
        for (string& s : A) {
            bool found = false;
            for (string& t : U) if (t == s) { found = true; break; }
            if (!found) U.push_back(s);
        }
        int n = (int)U.size();
        ov.assign(n, vector<int>(n, 0));
        succMask.assign(n, 0);
        // 计算两两最大重叠，记录每个串达到最大重叠的后继集合
        for (int i = 0; i < n; i++) {
            int best = -1;
            for (int j = 0; j < n; j++) if (i != j) {
                ov[i][j] = overlap(U[i], U[j]);
                if (ov[i][j] > best) { best = ov[i][j]; succMask[i] = 1 << j; }
                else if (ov[i][j] == best) succMask[i] |= 1 << j;
            }
        }
        res = "";
        for (string& s : A) res += s;   // 初始上界：全部拼接
        int full = (n >= 32) ? 0 : ((1 << n) - 1);
        for (int i = 0; i < n; i++)
            dfs(i, U[i], full & ~(1 << i));
        return res;
    }
private:
    vector<string> U;
    vector<vector<int>> ov;
    vector<int> succMask;
    string res;
};
