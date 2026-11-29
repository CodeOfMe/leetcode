// 1157. Online Majority Element In Subarray
import java.util.*;
class MajorityChecker {
    // dp[v] = 元素 v 的出现位置列表（递增）；occur = 按频率降序的 (频率, 值)
    Map<Integer, List<Integer>> dp = new HashMap<>();
    List<int[]> occur = new ArrayList<>(); // {频率, 值}
    public MajorityChecker(int[] arr) {
        for (int i = 0; i < arr.length; i++)
            dp.computeIfAbsent(arr[i], k -> new ArrayList<>()).add(i);
        for (Map.Entry<Integer, List<Integer>> e : dp.entrySet())
            occur.add(new int[]{e.getValue().size(), e.getKey()});
        occur.sort((a, b) -> b[0] - a[0]);
    }
    public int query(int left, int right, int threshold) {
        for (int[] oc : occur) {
            if (oc[0] < threshold) break; // 频率不足，后面更小，直接停
            List<Integer> l = dp.get(oc[1]);
            // bisect_left / bisect_right 统计 [left,right] 内个数
            int lo = lowerBound(l, left);
            int hi = upperBound(l, right);
            if (hi - lo >= threshold) return oc[1];
        }
        return -1;
    }
    int lowerBound(List<Integer> a, int x) {
        int lo = 0, hi = a.size();
        while (lo < hi) { int m = (lo + hi) / 2; if (a.get(m) < x) lo = m + 1; else hi = m; }
        return lo;
    }
    int upperBound(List<Integer> a, int x) {
        int lo = 0, hi = a.size();
        while (lo < hi) { int m = (lo + hi) / 2; if (a.get(m) <= x) lo = m + 1; else hi = m; }
        return lo;
    }
}
