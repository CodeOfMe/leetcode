// 189. Rotate Array
impl Solution {
    // 原地右旋 k 位（等价于 Python 的 nums[-n:]+nums[:-n]），用三次反转实现
    pub fn rotate(nums: &mut Vec<i32>, k: i32) {
        let n = (k as usize) % nums.len();
        if n == 0 { return; }
        nums.reverse();
        nums[..n].reverse();
        nums[n..].reverse();
    }
}
