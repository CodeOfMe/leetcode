// 53. Maximum Subarray
import java.util.*;
class Solution {
    public int maxSubArray(int[] nums) {
        // sm 累计和，mn 最小前缀和，mx 最大子数组和
        int sm = 0, mn = 0, mx = Integer.MIN_VALUE;
        for (int num : nums) {
            sm += num;
            mx = Math.max(mx, sm - mn);
            mn = Math.min(mn, sm);
        }
        return mx;
    }
}
