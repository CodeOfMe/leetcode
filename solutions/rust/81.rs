// 81. Search in Rotated Sorted Array II
impl Solution {
    // 含重复元素的旋转有序数组二分查找。
    pub fn search(nums: Vec<i32>, target: i32) -> bool {
        let n = nums.len();
        let mut l: i32 = 0;
        let mut r: i32 = n as i32 - 1;
        while l <= r {
            while l + 1 < n as i32 && nums[(l + 1) as usize] == nums[l as usize] {
                l += 1;
            }
            while r > 0 && nums[r as usize] == nums[(r - 1) as usize] {
                r -= 1;
            }
            let mid = (l + r) / 2;
            if nums[mid as usize] == target {
                return true;
            }
            let mut s = 0;
            if target < nums[l as usize] { s += 1; }
            if nums[l as usize] <= nums[mid as usize] { s += 1; }
            if nums[mid as usize] < target { s += 1; }
            if s == 2 {
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        false
    }
}
