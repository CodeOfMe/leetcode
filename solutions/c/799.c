// 799. Champagne Tower
#include "common.h"

// 自顶向下模拟每个杯子接收到的液体量，超过 1 的部分平均分给下方两个杯子。
double champagneTower(int poured, int query_row, int query_glass) {
    int rows = query_row + 1;
    double** glasses = (double**)malloc(sizeof(double*) * rows);
    for (int j = 0; j < rows; j++) {
        glasses[j] = (double*)calloc(j + 1, sizeof(double));
        glasses[j][0] = 0.0;
    }
    glasses[0][0] = poured;
    for (int i = 1; i < rows; i++) {
        for (int j = 0; j <= i; j++) {
            if (j - 1 >= 0 && glasses[i - 1][j - 1] > 1) glasses[i][j] += (glasses[i - 1][j - 1] - 1) / 2.0;
            if (j <= i - 1 && glasses[i - 1][j] > 1) glasses[i][j] += (glasses[i - 1][j] - 1) / 2.0;
        }
    }
    double v = glasses[query_row][query_glass];
    double ans = v <= 1 ? v : 1;
    for (int j = 0; j < rows; j++) free(glasses[j]);
    free(glasses);
    return ans;
}
