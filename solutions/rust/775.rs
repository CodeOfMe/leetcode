// 775. Global and Local Inversions
impl Solution {
    pub fn is_ideal_permutation(nums: Vec<i32>) -> bool {
        for (i, num) in nums.into_iter().enumerate() {
            let i = i as i32;
            if !(i - 1 <= num && num <= i + 1) {
                return false;
            }
        }
        true
    }
}
