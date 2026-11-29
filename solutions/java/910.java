// 910. Smallest Range II
import java.util.*;
class Solution {
    public int smallestRangeII(int[] nums, int k) {
        // 排序后枚举分割点：小的加 K，大的减 K，使极差最小
        Arrays.sort(nums);
        int n = nums.length;
        int minRange = nums[n - 1] - nums[0];
        for (int i = 0; i < n - 1; i++) {
            int maxVal = Math.max(nums[n - 1] - k, nums[i] + k);
            int minVal = Math.min(nums[0] + k, nums[i + 1] - k);
            minRange = Math.min(minRange, maxVal - minVal);
        }
        return minRange;
    }
}
