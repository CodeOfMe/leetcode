// 35. Search Insert Position
impl Solution {
    pub fn search_insert(nums: Vec<i32>, target: i32) -> i32 {
        // 使用 bisect_left 找到目标值应插入的位置，保持原有序列不变
        let mut lo: usize = 0;
        let mut hi: usize = nums.len();
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if nums[mid] < target {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo as i32
    }
}
