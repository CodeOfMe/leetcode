// 52. N-Queens II
#include "common.h"
class Solution {
public:
    int totalNQueens(int n) {
        // dfs 计算 n×n 棋盘上互不冲突的皇后放置方法总数
        int res = 0;
        vector<int> l(n, 0), r(n, 0), m(n, 0);
        dfs(n, 0, l, r, m, res);
        return res;
    }

private:
    // i 当前行索引，l/r 左右斜线掩码，m 列占用状态
    void dfs(int n, int i, vector<int> l, vector<int> r, vector<int>& m, int& res) {
        if (i == n) {
            res += 1;
            return;
        }
        // 更新左斜线掩码状态：整体左移并补 0
        for (int j = 0; j < n - 1; j++) l[j] = l[j + 1];
        l[n - 1] = 0;
        // 更新右斜线掩码状态：整体右移并补 0
        for (int j = n - 1; j > 0; j--) r[j] = r[j - 1];
        r[0] = 0;

        for (int j = 0; j < n; j++) {
            if (m[j] == 0 && l[j] == 0 && r[j] == 0) {
                m[j] = l[j] = r[j] = 1;
                dfs(n, i + 1, l, r, m, res);
                m[j] = l[j] = r[j] = 0;
            }
        }
    }
};
