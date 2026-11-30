// 416. Partition Equal Subset Sum
impl Solution {
    // 判断能否把 nums 分成两个和相等的子集：等价于能否选出若干数凑出总和的一半（0/1 背包）。
    pub fn can_partition(nums: Vec<i32>) -> bool {
        let sm: i32 = nums.iter().sum();
        if sm % 2 != 0 {
            return false;
        }
        let target = (sm / 2) as usize;

        let mut dp = vec![false; target + 1];
        dp[0] = true;

        for &num in &nums {
            let num = num as usize;
            for j in (num..=target).rev() {
                dp[j] = dp[j] || dp[j - num];
            }
        }
        dp[target]
    }
}
