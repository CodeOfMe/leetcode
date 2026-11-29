// 835. Image Overlap
#include "common.h"
class Solution {
public:
    int largestOverlap(vector<vector<int>>& A, vector<vector<int>>& B) {
        int n = (int)A.size(), best = 0;
        // 枚举所有平移量 (-n+1 .. n-1)
        for (int v = -n + 1; v <= n - 1; v++)
            for (int h = -n + 1; h <= n - 1; h++) {
                int ov = 0;
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < n; j++) {
                        int r = i + v, c = j + h;
                        if (r >= 0 && r < n && c >= 0 && c < n)
                            ov += A[i][j] && B[r][c];
                    }
                best = max(best, ov);
            }
        return best;
    }
};
