// 679. 24 Game
import java.util.*;

class Solution {
    // 忠实还原 Python 的 BFS：状态 a，a[0]=group1（NaN 表示 None），a[1]=group2，a[2..]=rest。
    public boolean judgePoint24(int[] nums) {
        int n = nums.length;
        List<double[]> q = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            double[] a = new double[n + 1];
            a[0] = Double.NaN;
            a[1] = nums[i];
            int k = 2;
            for (int j = 0; j < n; j++) if (j != i) a[k++] = nums[j];
            q.add(a);
        }
        while (!q.isEmpty()) {
            List<double[]> newq = new ArrayList<>();
            for (double[] a : q) {
                int total = a.length, r = total - 2;
                double g1 = a[0], g2 = a[1];
                boolean has1 = !Double.isNaN(g1);
                if (r == 0) {
                    if (has1 && g1 != 0.0) {
                        double[] cands = {g1 + g2, g1 - g2, g1 * g2, (g2 != 0.0) ? g1 / g2 : 0.0};
                        for (double res : cands) if (res >= 23.999 && res <= 24.0001) return true;
                    }
                    if ((!has1 || g1 == 0.0) && g2 >= 23.999 && g2 <= 24.0001) return true;
                }
                for (int i = 0; i < r; i++) {
                    double ri = a[2 + i];
                    double[] ng2 = {g2 + ri, g2 - ri, ri - g2, g2 * ri, g2 / ri};
                    for (double v : ng2) {
                        double[] b = new double[total - 1]; b[0] = g1; b[1] = v;
                        int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                        newq.add(b);
                    }
                    if (g2 != 0.0) {
                        double[] b = new double[total - 1]; b[0] = g1; b[1] = ri / g2;
                        int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                        newq.add(b);
                    }
                    if (has1) {
                        double[] ng1 = {g1 + g2, g1 - g2, g1 * g2};
                        for (double v : ng1) {
                            double[] b = new double[total - 1]; b[0] = v; b[1] = ri;
                            int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                            newq.add(b);
                        }
                        if (g2 != 0.0) {
                            double[] b = new double[total - 1]; b[0] = g1 / g2; b[1] = ri;
                            int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                            newq.add(b);
                        }
                    } else {
                        double[] b = new double[total - 1]; b[0] = g2; b[1] = ri;
                        int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                        newq.add(b);
                    }
                }
            }
            q = newq;
        }
        return false;
    }
}
