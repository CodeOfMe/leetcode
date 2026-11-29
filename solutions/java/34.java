// 34. Find First and Last Position of Element in Sorted Array
import java.util.*;
class Solution {
    // 用二分确定左右边界
    public int[] searchRange(int[] nums, int target) {
        int l = bisectLeft(nums, target);
        int r = bisectRight(nums, target) - 1;
        if (0 <= l && l <= r) return new int[]{l, r};
        return new int[]{-1, -1};
    }

    private int bisectLeft(int[] nums, int target) {
        int lo = 0, hi = nums.length;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < target) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }

    private int bisectRight(int[] nums, int target) {
        int lo = 0, hi = nums.length;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] <= target) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }
}
