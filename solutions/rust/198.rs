// 198. House Robber
impl Solution {
    // 打家劫舍：原地修改 nums，nums[i] 累加可从前 i-2 或 i-3 处偷到的最大值
    pub fn rob(mut nums: Vec<i32>) -> i32 {
        let n = nums.len();
        // 如果房子少于等于两栋，则直接返回最大值（空数组返回 0）
        if n <= 2 {
            return nums.iter().copied().max().unwrap_or(0);
        }

        nums[2] += nums[0]; // 第三栋房子的钱加上第一栋，因为不能连续偷盗
        // 从第三栋房子开始遍历到最后一栋
        for i in 3..n {
            // 对于当前房子 i，可选择不偷上一栋或上上栋的最大值加上当前房子的钱
            nums[i] += nums[i - 2].max(nums[i - 3]);
        }
        // 返回倒数第一和第二大的钱数中的较大者
        nums[n - 1].max(nums[n - 2])
    }
}
