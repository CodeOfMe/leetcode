// 238. Product of Array Except Self
class Solution {
    public int[] productExceptSelf(int[] nums) {
        // 先正向算前缀积存入结果，再反向乘上后缀积
        int n = nums.length;
        int[] res = new int[n];
        int m = 1;
        for (int i = 0; i < n; i++) { // 计算前缀积
            res[i] = m;
            m *= nums[i];
        }
        m = 1;
        for (int i = n - 1; i >= 0; i--) { // 结果 = 前缀积 * 后缀积
            res[i] *= m;
            m *= nums[i];
        }
        return res;
    }
}
