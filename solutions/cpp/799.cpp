// 799. Champagne Tower
#include "common.h"
class Solution {
public:
    // 自顶向下模拟每个杯子接收到的液体量，超过 1 平均分给下方两个杯子。
    double champagneTower(int poured, int query_row, int query_glass) {
        vector<vector<double>> glasses(query_row + 1);
        for (int j = 0; j <= query_row; j++) glasses[j].assign(j + 1, 0.0);
        glasses[0][0] = poured;
        for (int i = 1; i <= query_row; i++) {
            for (int j = 0; j <= i; j++) {
                if (j - 1 >= 0 && glasses[i - 1][j - 1] > 1) glasses[i][j] += (glasses[i - 1][j - 1] - 1) / 2.0;
                if (j <= i - 1 && glasses[i - 1][j] > 1) glasses[i][j] += (glasses[i - 1][j] - 1) / 2.0;
            }
        }
        double v = glasses[query_row][query_glass];
        return v <= 1 ? v : 1;
    }
};
