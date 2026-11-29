// 1020. Number of Enclaves
#include "common.h"
class Solution {
public:
    int m, n;
    vector<vector<int>>* gA;
    // DFS：把与边界连通的陆地全部置 0
    void dfs(int i, int j) {
        (*gA)[i][j] = 0;
        int dx[4] = {i - 1, i + 1, i, i};
        int dy[4] = {j, j, j - 1, j + 1};
        for (int k = 0; k < 4; k++) {
            int x = dx[k], y = dy[k];
            if (x >= 0 && x < m && y >= 0 && y < n && (*gA)[x][y]) dfs(x, y);
        }
    }
    int numEnclaves(vector<vector<int>>& A) {
        gA = &A;
        m = A.size(); n = A[0].size();
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (A[i][j] == 1 && (i == 0 || j == 0 || i == m - 1 || j == n - 1))
                    dfs(i, j);
        int sum = 0;
        for (auto& row : A) sum += accumulate(row.begin(), row.end(), 0);
        return sum;
    }
};
