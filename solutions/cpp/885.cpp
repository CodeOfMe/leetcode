// 885. Spiral Matrix III
#include "common.h"
class Solution {
public:
    vector<vector<int>> spiralMatrixIII(int R, int C, int r0, int c0) {
        // 方向：上、右、下、左
        int direct[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        vector<vector<int>> res;
        int n = R * C;
        res.push_back({r0, c0}); // 起点
        int l = 1, ind = 1;
        while ((int)res.size() < n) {
            for (int t = 0; t < 2; t++) { // 每层两个方向
                for (int s = 0; s < l; s++) {
                    r0 += direct[ind][0];
                    c0 += direct[ind][1];
                    if (0 <= r0 && r0 < R && 0 <= c0 && c0 < C)
                        res.push_back({r0, c0});
                }
                ind = (ind + 1) % 4; // 换方向
            }
            l += 1; // 步长增加
        }
        return res;
    }
};
