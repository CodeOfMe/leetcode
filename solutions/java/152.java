// 152. Maximum Product Subarray
import java.util.*;

class Solution {
    public int maxProduct(int[] nums) {
        // 标准动态规划：维护以当前元素结尾的最大/最小乘积（负数会翻转）
        int res = nums[0];
        int curMax = nums[0];
        int curMin = nums[0];

        for (int i = 1; i < nums.length; i++) {
            int num = nums[i];
            int a = curMax * num;
            int b = curMin * num;
            curMax = Math.max(num, Math.max(a, b));
            curMin = Math.min(num, Math.min(a, b));
            if (curMax > res) {
                res = curMax;
            }
        }

        return res;
    }
}
