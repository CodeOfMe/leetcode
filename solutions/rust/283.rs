// 283. Move Zeroes
impl Solution {
    pub fn move_zeroes(nums: &mut Vec<i32>) {
        // 把所有 0 移到末尾，非零元素保持原有相对顺序（与原 Python 结果等价）
        let mut write = 0usize;
        for i in 0..nums.len() {
            if nums[i] != 0 {
                nums[write] = nums[i];
                write += 1;
            }
        }
        while write < nums.len() {
            nums[write] = 0;
            write += 1;
        }
    }
}
