// 81. Search in Rotated Sorted Array II
class Solution {
    // 含重复元素的旋转有序数组二分查找。
    public boolean search(int[] nums, int target) {
        int l = 0, r = nums.length - 1, n = nums.length;
        while (l <= r) {
            while (l + 1 < n && nums[l + 1] == nums[l]) l++;
            while (r > 0 && nums[r] == nums[r - 1]) r--;
            int mid = (l + r) / 2;
            if (nums[mid] == target) return true;
            int s = 0;
            if (target < nums[l]) s++;
            if (nums[l] <= nums[mid]) s++;
            if (nums[mid] < target) s++;
            if (s == 2) {
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return false;
    }
}
