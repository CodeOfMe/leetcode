// 213. House Robber II
impl Solution {
    // 动态规划计算最大抢劫金额（原地修改传入副本）
    fn dp(&self, nums: &mut Vec<i32>) -> i32 {
        let n = nums.len();
        if n <= 2 {
            let mut mx = 0;
            for &v in nums.iter() {
                if v > mx {
                    mx = v;
                }
            }
            return mx; // max(nums or [0])
        }
        nums[2] += nums[0];
        for i in 3..n {
            // 当前房屋加上前两个或前三个房屋中较大的抢劫金额
            nums[i] += std::cmp::max(nums[i - 2], nums[i - 3]);
        }
        std::cmp::max(nums[n - 1], nums[n - 2])
    }

    pub fn rob(&self, nums: Vec<i32>) -> i32 {
        if nums.len() == 1 {
            return nums[0];
        }
        // dp(nums[:-1]) 与 dp(nums[1:])，各自在副本上计算
        let mut a = nums[..nums.len() - 1].to_vec();
        let mut b = nums[1..].to_vec();
        std::cmp::max(self.dp(&mut a), self.dp(&mut b))
    }
}
