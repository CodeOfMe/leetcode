// 287. Find the Duplicate Number
impl Solution {
    pub fn find_duplicate(nums: Vec<i32>) -> i32 {
        // 二分查找：统计落在 (mid, high] 区间内的元素个数，据此压缩区间
        let mut low = 0i32;
        let mut high = nums.len() as i32 - 1;
        while high - low > 1 {
            let mid = (high + low) / 2;
            let mut count = 0;
            for &k in &nums {
                if mid < k && k <= high {
                    count += 1;
                }
            }
            if count > high - mid {
                low = mid;
            } else {
                high = mid;
            }
        }
        high
    }
}
