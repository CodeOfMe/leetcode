// 327. 区间和的个数
impl Solution {
    // 返回有序切片中第一个 > key 的下标（bisect_right）
    fn bisect_right(a: &[i64], key: i64) -> usize {
        let (mut lo, mut hi) = (0usize, a.len());
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if a[mid] <= key {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo
    }

    // 返回有序切片中第一个 >= key 的下标（bisect_left）
    fn bisect_left(a: &[i64], key: i64) -> usize {
        let (mut lo, mut hi) = (0usize, a.len());
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if a[mid] < key {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo
    }

    pub fn count_range_sum(nums: Vec<i32>, lower: i32, upper: i32) -> i32 {
        // 维护一个有序的前缀和数组 sums，初始含 0
        let mut sums: Vec<i64> = vec![0];
        let mut sm: i64 = 0;
        let mut res: i64 = 0;

        for num in nums {
            sm += num as i64;
            // 统计区间和落在 [lower, upper] 内的子数组个数，用二分查找加速
            let r = Self::bisect_right(&sums, sm - lower as i64) as i64;
            let l = Self::bisect_left(&sums, sm - upper as i64) as i64;
            res += r - l;

            // 把新的前缀和插入有序数组，保持有序（bisect.insort）
            let pos = Self::bisect_left(&sums, sm);
            sums.insert(pos, sm);
        }
        res as i32
    }
}
