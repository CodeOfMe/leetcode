// 334. Increasing Triplet Subsequence
import java.util.*;
class Solution {
    public boolean increasingTriplet(int[] nums) {
        int n = nums.length;
        boolean[] flag = new boolean[n];
        int[] val = new int[n];

        // 第一遍：标记每个位置前是否有更小值
        boolean hasMn = false; int mn = 0;
        for (int i = 0; i < n; i++) {
            if (!hasMn || nums[i] < mn) { mn = nums[i]; hasMn = true; }
            flag[i] = !(mn >= nums[i]);
            val[i] = nums[i];
        }

        // 第二遍：在递增位里维护最小值，找更大值
        hasMn = false;
        for (int i = 0; i < n; i++) {
            if (flag[i] && (!hasMn || val[i] < mn)) {
                mn = val[i]; hasMn = true;
            } else if (hasMn && mn < val[i]) {
                return true;
            }
        }
        return false;
    }
}
