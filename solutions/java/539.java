// 539. Minimum Time Difference
import java.util.*;
class Solution {
    // 忠实移植 Python：每个时间转分钟，排序后求相邻最小差，并考虑跨午夜。
    int getMinute(String t) {
        int h = (t.charAt(0) - '0') * 10 + (t.charAt(1) - '0');
        int m = (t.charAt(3) - '0') * 10 + (t.charAt(4) - '0');
        return h * 60 + m;
    }

    public int findMinDifference(List<String> timePoints) {
        int n = timePoints.size();
        int[] tp = new int[n];
        for (int i = 0; i < n; i++) tp[i] = getMinute(timePoints.get(i));
        Arrays.sort(tp);
        int mn = Integer.MAX_VALUE;
        for (int i = 0; i < n - 1; i++) {
            mn = Math.min(mn, tp[i + 1] - tp[i]);
            if (mn == 0) return 0;
        }
        return Math.min(mn, 1440 + tp[0] - tp[n - 1]);
    }
}
