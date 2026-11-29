// 164. Maximum Gap
import java.util.*;

class Solution {
    public int maximumGap(int[] nums) {
        // 1. 数量小于 2 直接返回 0
        if (nums.length < 2) {
            return 0;
        }

        int n = nums.length;
        long mn = nums[0], mx = nums[0];
        for (int x : nums) {
            if (x < mn) mn = x;
            if (x > mx) mx = x;
        }
        // 桶大小，+1 处理极端情况（如所有数相同）
        long bSize = Math.max(1L, (mx - mn) / n + 1);
        long bNum = (mx - mn) / bSize + 1;
        // 每个桶记录 [最小值, 最大值]，用 double 充当 inf 哨兵
        double[][] buckets = new double[(int) bNum][2];
        for (int i = 0; i < (int) bNum; i++) {
            buckets[i][0] = Double.POSITIVE_INFINITY;
            buckets[i][1] = Double.NEGATIVE_INFINITY;
        }

        for (int x : nums) {
            int ind = (int) (((long) x - mn) / bSize);
            if (x < buckets[ind][0]) buckets[ind][0] = x;
            if (x > buckets[ind][1]) buckets[ind][1] = x;
        }

        int gap = 0;
        for (int i = 1; i < (int) bNum; i++) {
            if (buckets[i][0] == Double.POSITIVE_INFINITY) {
                buckets[i][0] = buckets[i - 1][0];
                buckets[i][1] = buckets[i - 1][1];
            }
            gap = (int) Math.max(gap, buckets[i][0] - buckets[i - 1][1]);
        }

        return gap;
    }
}
