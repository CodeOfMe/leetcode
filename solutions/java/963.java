// 963. Minimum Area Rectangle II
import java.util.*;
class Solution {
    // 最小自由矩形面积：三重枚举顶点 i<j<k，若以 i 为直角顶点
    // （向量 i->j 与 i->k 垂直）且第四点存在，则构成矩形，取最小面积。
    public double minAreaFreeRect(int[][] points) {
        Set<Long> st = new HashSet<>();
        for (int[] p : points) st.add(((long) p[0] << 32) | (p[1] & 0xffffffffL));
        int n = points.length;
        double mn = Double.POSITIVE_INFINITY;
        for (int i = 0; i < n; i++) {
            int x1 = points[i][0], y1 = points[i][1];
            for (int j = i + 1; j < n; j++) {
                int x2 = points[j][0], y2 = points[j][1];
                for (int k = j + 1; k < n; k++) {
                    int x3 = points[k][0], y3 = points[k][1];
                    // 检查 i 处是否为直角：(x3-x1)*(x2-x1)+(y3-y1)*(y2-y1)==0
                    if ((x3 - x1) * (x2 - x1) + (y3 - y1) * (y2 - y1) != 0) continue;
                    int x4 = x3 + (x2 - x1), y4 = y3 + (y2 - y1);
                    if (!st.contains(((long) x4 << 32) | (y4 & 0xffffffffL))) continue;
                    double a1 = Math.sqrt((double) ((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
                    double a2 = Math.sqrt((double) ((x3 - x1) * (x3 - x1) + (y3 - y1) * (y3 - y1)));
                    mn = Math.min(mn, a1 * a2);
                }
            }
        }
        return mn < Double.POSITIVE_INFINITY ? mn : 0.0;
    }
}
