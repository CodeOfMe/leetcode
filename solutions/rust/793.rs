// 793. Preimage Size of Factorial Zeroes Function
impl Solution {
    // 计算 num! 中因子 5 的个数
    fn count(num: i64) -> i64 {
        let mut num = num;
        let mut cnt = 0;
        while num != 0 {
            cnt += num / 5;
            num /= 5;
        }
        cnt
    }

    // 二分查找最小的 l 使 count(l) >= K，再判断 count(l) 是否恰为 K
    pub fn preimage_size_fzf(k: i32) -> i32 {
        let k = k as i64;
        let mut l: i64 = 0;
        let mut r: i64 = i64::MAX; // 2^63 - 1
        while l < r {
            let mid = l + (r - l) / 2; // 避免 l+r 溢出
            if Self::count(mid) < k {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        if Self::count(l) == k {
            (5 - (l % 5)) as i32
        } else {
            0
        }
    }
}
