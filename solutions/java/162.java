// 162. Find Peak Element
import java.util.*;

class Solution {
    public int findPeakElement(int[] nums) {
        int l = 0, r = nums.length - 1, n = nums.length;

        // 使用二分查找进行优化
        while (l <= r) {
            int mid = (l + r) / 2;
            // 处理边界情况，获取前后元素值，用 Integer.MIN_VALUE 充当 -inf
            int pre = (mid == 0) ? Integer.MIN_VALUE : nums[mid - 1];
            int after = (mid == n - 1) ? Integer.MIN_VALUE : nums[mid + 1];

            // 当前元素为峰值返回其索引
            if (pre < nums[mid] && nums[mid] > after) return mid;

            // 根据比较结果调整左右指针位置
            else if (pre > nums[mid]) r = mid - 1;
            else l = mid + 1;
        }
        return -1;
    }
}
