// 1252. Cells with Odd Values in a Matrix
#include "common.h"
class Solution {
public:
    // 统计每行每列被 increment 次数；格子 (i,j) 改 row[i]+col[j] 次，奇数即计数
    int oddCells(int n, int m, vector<vector<int>>& indices) {
        vector<int> row(n, 0), col(m, 0);
        for (auto& v : indices) { row[v[0]]++; col[v[1]]++; }
        int ans = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                ans += (row[i] + col[j]) % 2;
        return ans;
    }
};
