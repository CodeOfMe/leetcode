// 840. Magic Squares In Grid
#include "common.h"
class Solution {
public:
    int numMagicSquaresInside(vector<vector<int>>& grid) {
        int res = 0, R = (int)grid.size(), C = grid.empty() ? 0 : (int)grid[0].size();
        for (int i = 0; i + 2 < R; i++)
            for (int j = 0; j + 2 < C; j++) {
                int s0 = grid[i][j] + grid[i][j + 1] + grid[i][j + 2];
                int s1 = grid[i + 1][j] + grid[i + 1][j + 1] + grid[i + 1][j + 2];
                int s2 = grid[i + 2][j] + grid[i + 2][j + 1] + grid[i + 2][j + 2];
                int c0 = grid[i][j] + grid[i + 1][j] + grid[i + 2][j];
                int c1 = grid[i][j + 1] + grid[i + 1][j + 1] + grid[i + 2][j + 1];
                int c2 = grid[i][j + 2] + grid[i + 1][j + 2] + grid[i + 2][j + 2];
                int d1 = grid[i][j] + grid[i + 1][j + 1] + grid[i + 2][j + 2];
                int d2 = grid[i + 2][j] + grid[i + 1][j + 1] + grid[i][j + 2];
                if (s0 == s1 && s1 == s2 && s2 == c0 && c0 == c1 && c1 == c2 && c2 == d1 && d1 == d2) {
                    set<int> st;
                    for (int a = 0; a < 3; a++)
                        for (int b = 0; b < 3; b++)
                            st.insert(grid[i + a][j + b]);
                    bool ok = (st.size() == 9);
                    for (int v = 1; v <= 9 && ok; v++) if (!st.count(v)) ok = false;
                    if (ok) res++;
                }
            }
        return res;
    }
};
