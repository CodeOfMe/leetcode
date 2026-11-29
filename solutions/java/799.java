// 799. Champagne Tower
import java.util.*;
class Solution {
    public double champagneTower(int poured, int query_row, int query_glass) {
        // glasses[i][j] 记录第 i 行第 j 个杯子接收到的总量
        double[][] glasses = new double[query_row + 1][];
        for (int j = 0; j <= query_row; j++) {
            glasses[j] = new double[j + 1];
        }
        glasses[0][0] = poured;
        for (int i = 1; i <= query_row; i++) {
            for (int j = 0; j <= i; j++) {
                // 上一层左上杯子溢出时向下流一半
                if (j - 1 >= 0 && glasses[i - 1][j - 1] > 1) glasses[i][j] += (glasses[i - 1][j - 1] - 1) / 2;
                // 上一层正上杯子溢出时向下流一半
                if (j <= i - 1 && glasses[i - 1][j] > 1) glasses[i][j] += (glasses[i - 1][j] - 1) / 2;
            }
        }
        double v = glasses[query_row][query_glass];
        return v <= 1 ? v : 1;
    }
}
