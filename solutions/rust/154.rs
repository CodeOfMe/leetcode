// 154. 寻找旋转排序数组中的最小值 II (含重复)
impl Solution {
    pub fn find_min(nums: Vec<i32>) -> i32 {
        if nums.is_empty() {
            return 0;
        }
        let mut l: i64 = 0;
        let mut r: i64 = nums.len() as i64 - 1;
        let mut res = nums[0];
        while l <= r {
            // 去除重复的左边界
            while l < r && nums[l as usize] == nums[(l + 1) as usize] {
                l += 1;
            }
            // 去除重复的右边界
            while l < r && nums[r as usize] == nums[(r - 1) as usize] {
                r -= 1;
            }

            let mid = (l + r) / 2;
            if nums[mid as usize] >= nums[0] {
                l = mid + 1;
            } else {
                r = mid - 1;
                res = res.min(nums[mid as usize]);
            }
        }
        res
    }
}
