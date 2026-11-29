// 162. 寻找峰值 (二分查找)
impl Solution {
    pub fn find_peak_element(nums: Vec<i32>) -> i32 {
        let n = nums.len() as i64;
        let mut l: i64 = 0;
        let mut r: i64 = n - 1;
        while l <= r {
            let mid = (l + r) / 2;
            let midv = nums[mid as usize] as i64;
            // 边界视为负无穷
            let pre = if mid == 0 { i64::MIN } else { nums[(mid - 1) as usize] as i64 };
            let after = if mid == n - 1 { i64::MIN } else { nums[(mid + 1) as usize] as i64 };

            if pre < midv && midv > after {
                return mid as i32;
            } else if pre > midv {
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        0
    }
}
