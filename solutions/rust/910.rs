// 910. Smallest Range II
impl Solution {
    pub fn smallest_range_ii(mut nums: Vec<i32>, k: i32) -> i32 {
        // 排序后枚举分割点：小的加 K，大的减 K，使极差最小
        nums.sort_unstable();
        let n = nums.len();
        let mut min_range = nums[n - 1] - nums[0];
        for i in 0..n - 1 {
            let max_val = (nums[n - 1] - k).max(nums[i] + k);
            let min_val = (nums[0] + k).min(nums[i + 1] - k);
            min_range = min_range.min(max_val - min_val);
        }
        min_range
    }
}
