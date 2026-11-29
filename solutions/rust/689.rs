// 689. Maximum Sum of 3 Non-Overlapping Subarrays
impl Solution {
    // 用滑动窗口预先算出每个起点的子数组和，再从右往左维护最优，与 Python 思路一致
    pub fn max_sum_of_three_subarrays(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let n = nums.len();
        let k = k as usize;
        let mut single = vec![0i64; n];
        let mut cur: i64 = 0;
        for i in 0..(k - 1) {
            cur += nums[i] as i64;
        }
        for i in (k - 1)..n {
            cur += nums[i] as i64;
            single[i - k + 1] = cur;
            cur -= nums[i - k + 1] as i64;
        }
        // dbl[i] = (两子数组和, 第一个起点, 第二个起点)
        let mut dbl: Vec<(i64, usize, usize)> = vec![(0, 0, 0); n];
        let mut best_sum = single[n - k];
        let mut best_idx = n - k;
        let mut i = n - k;
        loop {
            if single[i] >= best_sum {
                best_sum = single[i];
                best_idx = i;
            }
            dbl[i - k] = (best_sum + single[i - k], i - k, best_idx);
            if i == 2 * k {
                break;
            }
            i -= 1;
        }
        let mut sc = dbl[n - 2 * k].0;
        let mut sa = dbl[n - 2 * k].1;
        let mut sb = dbl[n - 2 * k].2;
        let mut sm: i64 = 0;
        let (mut ra, mut rb, mut rc) = (0usize, 0usize, 0usize);
        let mut i = n - 2 * k;
        loop {
            if dbl[i].0 >= sc {
                sc = dbl[i].0;
                sa = dbl[i].1;
                sb = dbl[i].2;
            }
            if single[i - k] + sc >= sm {
                sm = single[i - k] + sc;
                ra = i - k;
                rb = sa;
                rc = sb;
            }
            if i == k {
                break;
            }
            i -= 1;
        }
        vec![ra as i32, rb as i32, rc as i32]
    }
}
