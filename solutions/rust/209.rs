// 209. Minimum Size Subarray Sum
impl Solution {
    pub fn min_sub_array_len(target: i32, nums: Vec<i32>) -> i32 {
        // 滑动窗口：l 左指针，res 结果，curr 当前子数组和。
        let n = nums.len();
        let mut l = 0usize;
        let mut res = n + 1;
        let mut curr = 0i32;
        for r in 0..n {
            curr += nums[r];
            while curr >= target {
                res = res.min(r - l + 1);
                curr -= nums[l];
                l += 1;
            }
        }
        if res < n + 1 { res as i32 } else { 0 }
    }
}
