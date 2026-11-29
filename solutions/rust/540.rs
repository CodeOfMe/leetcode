// 540. Single Element in a Sorted Array
impl Solution {
    // 忠实移植 Python 的二分查找：mid 与相邻相等时按 mid 奇偶决定搜索区间，否则即答案。
    pub fn single_non_duplicate(nums: Vec<i32>) -> i32 {
        let len = nums.len();
        let mut left = 0isize;
        let mut right = len as isize - 1;
        while left <= right {
            let mid = (left + right) / 2;
            let m = mid as usize;
            if m + 1 < len && nums[m] == nums[m + 1] {
                if mid % 2 == 0 {
                    left = mid + 2;
                } else {
                    right = mid - 1;
                }
            } else if m >= 1 && nums[m] == nums[m - 1] {
                if mid % 2 == 0 {
                    right = mid - 2;
                } else {
                    left = mid + 1;
                }
            } else {
                return nums[m];
            }
        }
        -1 // 按题意不会到达
    }
}
