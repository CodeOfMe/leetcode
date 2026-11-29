// 628. Maximum Product of Three Numbers
impl Solution {
    pub fn maximum_product(mut nums: Vec<i32>) -> i32 {
        // 对数字列表进行排序，以方便获取最大值和最小值
        nums.sort_unstable();
        let n = nums.len();
        // 计算最后三个数的乘积 和 第一个数与前两个最小数的乘积 的最大值
        let a = nums[n - 1] * nums[n - 2] * nums[n - 3];
        let b = nums[0] * nums[1] * nums[n - 1];
        a.max(b)
    }
}
