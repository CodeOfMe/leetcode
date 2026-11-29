// 674. Longest Continuous Increasing Subsequence
impl Solution {
    // 一次遍历，维护当前连续递增长度 curr 与全局最大 mx
    pub fn find_length_of_lcis(nums: Vec<i32>) -> i32 {
        if nums.is_empty() {
            return 0;
        }
        let (mut curr, mut mx) = (1, 1);
        for i in 0..nums.len() - 1 {
            if nums[i + 1] > nums[i] {
                curr += 1;
                mx = mx.max(curr);
            } else {
                curr = 1;
            }
        }
        mx
    }
}
