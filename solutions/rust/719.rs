// 719. Find K-th Smallest Pair Distance
impl Solution {
    // 计算差值不超过 value 的对数：对每个 i，用二分找第一个 > array[i]+value 的位置（从 i 起），
    // 减去 i+1 得到满足条件的对数。忠实还原 Python 的 bisect_right 思路。
    fn count_pairs_lte(a: &[i32], value: i32) -> i32 {
        let n = a.len();
        let mut total = 0;
        for i in 0..n {
            let target = a[i] + value;
            let (mut lo, mut hi) = (i, n);
            while lo < hi {
                let mid = lo + (hi - lo) / 2;
                if a[mid] <= target {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            total += lo as i32 - i as i32 - 1;
        }
        total
    }

    pub fn smallest_distance_pair(mut nums: Vec<i32>, k: i32) -> i32 {
        nums.sort_unstable();
        let n = nums.len();
        // low 取相邻元素最小差值，high 取整个数组最大差值
        let mut low = i32::MAX;
        for i in 0..n - 1 {
            low = low.min(nums[i + 1] - nums[i]);
        }
        let mut high = nums[n - 1] - nums[0];
        // 二分查找：找最小的 mid 使差值不超过 mid 的对数 >= k
        while low < high {
            let mid = low + (high - low) / 2;
            if Self::count_pairs_lte(&nums, mid) < k {
                low = mid + 1;
            } else {
                high = mid;
            }
        }
        low
    }
}
