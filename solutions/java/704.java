// 704. Binary Search
import java.util.*;
class Solution {
    // 二分查找：命中返回下标，否则 -1（等价于 bisect_left 再判存在性）
    public int search(int[] nums, int target) {
        int lo = 0, hi = nums.length;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < target) lo = mid + 1;
            else hi = mid;
        }
        return (lo < nums.length && nums[lo] == target) ? lo : -1;
    }
}
