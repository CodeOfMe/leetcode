// 27. Remove Element
impl Solution {
    pub fn remove_element(nums: &mut Vec<i32>, val: i32) -> i32 {
        // 双指针：把不等于 val 的元素依次前移，返回新长度
        let mut i = 0usize;
        for k in 0..nums.len() {
            if nums[k] != val {
                nums[i] = nums[k];
                i += 1;
            }
        }
        i as i32
    }
}
