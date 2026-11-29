// 813. Largest Sum of Averages
impl Solution {
    // 记忆化搜索：search(n, k) 表示把前 n 个数分成 k 组的最大平均分之和
    fn search(a: &Vec<i32>, i: usize, k: usize, memo: &mut Vec<Vec<f64>>, seen: &mut Vec<Vec<bool>>) -> f64 {
        if i < k {
            return 0.0;
        }
        if seen[i][k] {
            return memo[i][k];
        }
        seen[i][k] = true;
        if k == 1 {
            let mut s = 0.0;
            for j in 0..i {
                s += a[j] as f64;
            }
            memo[i][k] = s / (i as f64);
            return memo[i][k];
        }
        let mut cur = 0.0;
        let mut best = 0.0;
        let mut p = i - 1;
        loop {
            cur += a[p] as f64;
            let cand = Self::search(a, p, k - 1, memo, seen) + cur / ((i - p) as f64);
            if cand > best {
                best = cand;
            }
            if p == 1 {
                break;
            }
            p -= 1;
        }
        memo[i][k] = best;
        best
    }

    pub fn largest_sum_of_averages(nums: Vec<i32>, k: i32) -> f64 {
        let n = nums.len();
        let k = k as usize;
        let mut memo = vec![vec![0.0; k + 1]; n + 1];
        let mut seen = vec![vec![false; k + 1]; n + 1];
        Self::search(&nums, n, k, &mut memo, &mut seen)
    }
}
