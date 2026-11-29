// 80. Remove Duplicates from Sorted Array II
impl Solution {
    // 允许每个值最多重复两次：i 是写指针，j 是读指针。
    pub fn remove_duplicates(nums: &mut Vec<i32>) -> i32 {
        let n = nums.len();
        let mut i: usize = 2;
        let mut j: usize = 2;
        while j < n {
            if nums[i - 2] != nums[j] {
                nums[i] = nums[j];
                i += 1;
            }
            j += 1;
        }
        std::cmp::min(i, n) as i32
    }
}
