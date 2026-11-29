// 674. Longest Continuous Increasing Subsequence
import java.util.*;
class Solution {
    // 一次遍历，维护当前连续递增长度 curr 与全局最大 mx
    public int findLengthOfLCIS(int[] nums) {
        if (nums.length == 0) return 0;
        int curr = 1, mx = 1;
        for (int i = 0; i + 1 < nums.length; i++) {
            if (nums[i + 1] > nums[i]) {
                curr++;
                mx = Math.max(mx, curr);
            } else {
                curr = 1;
            }
        }
        return mx;
    }
}
