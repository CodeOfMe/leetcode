// 1187. Make Array Strictly Increasing
import java.util.*;
class Solution {
    // DP：dp[key]=最小交换次数；arr2 排序后用二分查找替换值
    public int makeArrayIncreasing(int[] arr1, int[] arr2) {
        Arrays.sort(arr2);
        Map<Integer, Integer> dp = new HashMap<>();
        dp.put(-1, 0); // 初始状态：上一元素 -1，0 次交换

        for (int i : arr1) {
            Map<Integer, Integer> tmp = new HashMap<>();
            for (Map.Entry<Integer, Integer> e : dp.entrySet()) {
                int key = e.getKey(), cost = e.getValue();
                if (i > key) { // 当前元素直接继承上一状态
                    tmp.merge(i, cost, Math::min);
                }
                // 用 arr2 中大于 key 的最小值替换当前元素
                int loc = upperBound(arr2, key);
                if (loc < arr2.length) {
                    tmp.merge(arr2[loc], cost + 1, Math::min);
                }
            }
            dp = tmp;
        }

        if (dp.isEmpty()) return -1;
        int res = Integer.MAX_VALUE;
        for (int v : dp.values()) res = Math.min(res, v);
        return res;
    }

    // 第一个 > key 的下标
    private int upperBound(int[] a, int key) {
        int l = 0, r = a.length;
        while (l < r) {
            int m = l + (r - l) / 2;
            if (a[m] <= key) l = m + 1; else r = m;
        }
        return l;
    }
}
