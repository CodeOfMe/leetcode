// 35. Search Insert Position
import java.util.*;
class Solution {
    // 用二分找到 target 应插入的位置，保持序列有序
    public int searchInsert(int[] nums, int target) {
        int lo = 0, hi = nums.length;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < target) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }
}
