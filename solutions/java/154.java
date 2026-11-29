// 154. Find Minimum in Rotated Sorted Array II
import java.util.*;

class Solution {
    // 寻找旋转排序数组中的最小值（含重复元素）。
    public int findMin(int[] nums) {
        int l = 0, r = nums.length - 1;
        int res = nums.length > 0 ? nums[0] : Integer.MAX_VALUE;
        while (l <= r) {
            // 去除重复的左边界
            while (l < r && nums[l] == nums[l + 1]) {
                l++;
            }
            // 去除重复的右边界
            while (l < r && nums[r] == nums[r - 1]) {
                r--;
            }

            int mid = (l + r) / 2;
            if (nums[mid] >= nums[0]) {
                l = mid + 1;
            } else {
                r = mid - 1;
                res = Math.min(res, nums[mid]);
            }
        }
        return res;
    }
}
