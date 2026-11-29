// 704. Binary Search
impl Solution {
    // 二分查找：命中返回下标，否则 -1（等价于 bisect_left 再判存在性）
    pub fn search(nums: Vec<i32>, target: i32) -> i32 {
        let (mut lo, mut hi) = (0usize, nums.len());
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if nums[mid] < target {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        if lo < nums.len() && nums[lo] == target {
            lo as i32
        } else {
            -1
        }
    }
}
