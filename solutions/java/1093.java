// 1093. Statistics from a Large Sample
import java.util.*;
class Solution {
    // bisectRight：返回第一个使 acc[idx] > x 的下标（等价 Python 的 bisect.bisect）
    int bisectRight(long[] acc, long x) {
        int lo = 0, hi = acc.length;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (acc[mid] <= x) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }

    // 计算统计量：最小值、最大值、均值、中位数和众数。返回 5 个 double。
    public double[] sampleStats(int[] count) {
        int n = count.length;
        // 累积计数 acc，用于计算均值、中位数
        long[] acc = new long[n];
        long run = 0;
        for (int i = 0; i < n; i++) { run += count[i]; acc[i] = run; }
        long total = acc[n - 1];

        // 构造有效数据 arr = [(i, count[i])]，并计算均值与众数
        double meanNum = 0.0; // sum(i * c)
        int minVal = -1, maxVal = -1;
        long modeCnt = -1; int modeVal = 0;
        for (int i = 0; i < n; i++) {
            if (count[i] == 0) continue;
            if (minVal == -1) minVal = i;
            maxVal = i;
            meanNum += (double) i * (double) count[i];
            // 众数取出现次数最多的数值（Python max 取首个最大，等价于严格大于才更新）
            if ((long) count[i] > modeCnt) { modeCnt = count[i]; modeVal = i; }
        }

        double mean = meanNum / (double) total;

        // 中位数：在累积计数数组中找两个中间位置的索引（bisect_right）
        int m1 = bisectRight(acc, (total - 1) / 2);
        int m2 = bisectRight(acc, total / 2);

        return new double[]{(double) minVal, (double) maxVal, mean, (m1 + m2) / 2.0, (double) modeVal};
    }
}
