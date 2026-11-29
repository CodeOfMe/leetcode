// 628. Maximum Product of Three Numbers
import java.util.*;
class Solution {
    public int maximumProduct(int[] nums) {
        // 对数字列表进行排序，以方便获取最大值和最小值
        Arrays.sort(nums);
        int n = nums.length;
        // 计算最后三个数的乘积 和 第一个数与前两个最小数的乘积 的最大值
        return Math.max(nums[n - 1] * nums[n - 2] * nums[n - 3],
                        nums[0] * nums[1] * nums[n - 1]);
    }
}
