// 689. Maximum Sum of 3 Non-Overlapping Subarrays
import java.util.*;
class Solution {
    public int[] maxSumOfThreeSubarrays(int[] nums, int k) {
        int n = nums.length;
        int[] single = new int[n];
        int cur = 0;
        for (int i = 0; i < k - 1; i++) cur += nums[i];
        for (int i = k - 1; i < n; i++) {
            cur += nums[i];
            single[i - k + 1] = cur;
            cur -= nums[i - k + 1];
        }
        // dbl[i] = {两子数组和, 第一个起点, 第二个起点}
        int[][] dbl = new int[n][3];
        int bestSum = single[n - k], bestIdx = n - k;
        for (int i = n - k; i >= 2 * k; i--) {
            if (single[i] >= bestSum) { bestSum = single[i]; bestIdx = i; }
            dbl[i - k][0] = bestSum + single[i - k];
            dbl[i - k][1] = i - k;
            dbl[i - k][2] = bestIdx;
        }
        int sc = dbl[n - 2 * k][0], sa = dbl[n - 2 * k][1], sb = dbl[n - 2 * k][2];
        int sm = 0, ra = 0, rb = 0, rc = 0;
        for (int i = n - 2 * k; i >= k; i--) {
            if (dbl[i][0] >= sc) { sc = dbl[i][0]; sa = dbl[i][1]; sb = dbl[i][2]; }
            if (single[i - k] + sc >= sm) {
                sm = single[i - k] + sc;
                ra = i - k; rb = sa; rc = sb;
            }
        }
        return new int[]{ra, rb, rc};
    }
}
