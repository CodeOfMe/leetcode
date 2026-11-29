// 16. 3Sum Closest
import java.util.*;
class Solution {
    public int threeSumClosest(int[] nums, int target) {
        // 排序后用双指针找最接近 target 的三数之和
        int res = 0, diff = Integer.MAX_VALUE;
        Arrays.sort(nums);
        int n = nums.length;
        for (int i = 0; i < n; i++) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;  // 跳过重复元素
            int l = i + 1, r = n - 1;
            while (l < r) {
                int sm = nums[i] + nums[l] + nums[r];
                int d = Math.abs(sm - target);
                if (d < diff) { diff = d; res = sm; }
                if (sm < target) l++;
                else if (sm > target) r--;
                else return res;    // 命中 target，直接返回
            }
        }
        return res;
    }
}
