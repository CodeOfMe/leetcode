// 812. Largest Triangle Area
import java.util.*;
class Solution {
    // 枚举所有三点组合，用鞋带公式取绝对值的一半，取最大。
    public double largestTriangleArea(int[][] points) {
        int n = points.length;
        double best = 0.0;
        for (int a = 0; a < n; a++) {
            for (int b = a + 1; b < n; b++) {
                for (int c = b + 1; c < n; c++) {
                    double x1 = points[a][0], y1 = points[a][1];
                    double x2 = points[b][0], y2 = points[b][1];
                    double x3 = points[c][0], y3 = points[c][1];
                    double area = 0.5 * Math.abs(x2 * y3 + x1 * y2 + x3 * y1
                                                 - x3 * y2 - x2 * y1 - x1 * y3);
                    if (area > best) best = area;
                }
            }
        }
        return best;
    }
}
