// 1235. Maximum Profit in Job Scheduling
import java.util.*;
class Solution {
    public int jobScheduling(int[] startTime, int[] endTime, int[] profit) {
        int n = startTime.length;
        int[][] jobs = new int[n][3];
        for (int i = 0; i < n; i++) jobs[i] = new int[]{startTime[i], endTime[i], profit[i]};
        Arrays.sort(jobs, (a, b) -> Integer.compare(a[1], b[1])); // 按结束时间排序
        // dp 对应 Python 里 dp=[[0,0]]，保存 (结束时间, 最大收益)
        int[] dpE = new int[n + 1];
        int[] dpV = new int[n + 1];
        int dn = 1; dpE[0] = 0; dpV[0] = 0;
        for (int[] job : jobs) {
            int s = job[0], e = job[1], p = job[2];
            // bisect(dp, [s+1]) - 1：最后一个 end <= s 的下标
            int lo = 0, hi = dn; // 第一个 end > s 的位置
            while (lo < hi) { int mid = (lo + hi) / 2; if (dpE[mid] <= s) lo = mid + 1; else hi = mid; }
            int i = lo - 1;
            if (dpV[i] + p > dpV[dn - 1]) { dpE[dn] = e; dpV[dn] = dpV[i] + p; dn++; }
        }
        return dpV[dn - 1];
    }
}
