// 209. Minimum Size Subarray Sum
import java.util.*;

class Solution {
    public int minSubArrayLen(int target, int[] nums) {
        // 滑动窗口：l 左指针，res 结果，curr 当前子数组和。
        int l = 0, res = nums.length + 1, curr = 0;
        for (int r = 0; r < nums.length; r++) {
            curr += nums[r];
            while (curr >= target) {
                res = Math.min(res, r - l + 1);
                curr -= nums[l++];
            }
        }
        return res < nums.length + 1 ? res : 0;
    }
}
