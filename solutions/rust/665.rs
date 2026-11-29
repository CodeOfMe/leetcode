// 665. Non-decreasing Array
impl Solution {
    fn is_sorted(a: &[i32]) -> bool {
        a.windows(2).all(|w| w[0] <= w[1])
    }

    // 找到首个 nums[i] > nums[i+1]，尝试两种修正，都失败则返回 false
    pub fn check_possibility(nums: Vec<i32>) -> bool {
        let n = nums.len();
        for i in 0..n.saturating_sub(1) {
            if nums[i] > nums[i + 1] {
                let mut mod1 = nums.clone();
                let mut mod2 = nums.clone();
                mod1[i] = nums[i + 1];
                mod2[i + 1] = nums[i];
                if !Self::is_sorted(&mod1) && !Self::is_sorted(&mod2) {
                    return false;
                }
            }
        }
        true
    }
}
