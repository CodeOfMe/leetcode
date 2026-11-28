// 85. Maximal Rectangle
#include "common.h"
class Solution {
public:
    // 在 int 副本里把每个 1 位置改写为向左连续 1 的个数，再向上枚举求最大全 1 矩形
    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty()) return 0;
        int m = (int)matrix.size(), n = (int)matrix[0].size();
        if (n == 0) return 0;

        vector<vector<int>> a(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                a[i][j] = matrix[i][j] - '0';

        int res = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (a[i][j] != 0) {
                    // 当前位置不是 0，更新为左边连续 1 的数量
                    if (j > 0 && a[i][j - 1] != 0) a[i][j] = a[i][j - 1] + 1;
                    else a[i][j] = 1;

                    // 向上枚举，记录最小宽度和累计面积
                    int mn = a[i][j], sm = 0, k = i + 1;
                    while (k > 0 && a[k - 1][j] != 0) {
                        if (a[k - 1][j] < mn) {
                            sm = (i - k + 2) * a[k - 1][j];
                            mn = a[k - 1][j];
                        } else {
                            sm += mn;
                        }
                        res = max(res, sm);
                        k--;
                    }
                }
            }
        }
        return res;
    }
};
