// 215. Kth Largest Element in an Array
import java.util.*;
class Solution {
    // Python 用 heapq.nlargest(k, nums)[-1]，即第 k 大；排序后取 nums[n-k] 等价
    public int findKthLargest(int[] nums, int k) {
        Arrays.sort(nums);
        return nums[nums.length - k];
    }
}
