// 546. Remove Boxes
impl Solution {
    // 忠实移植 Python 的三维记忆化 DP。memo 用 (i*n + j)*n + k 展平成一维数组。
    fn dp(i: usize, j: usize, k: usize, a: &Vec<i32>, n: usize,
          memo: &mut Vec<i32>, done: &mut Vec<bool>) -> i32 {
        if i > j { return 0; }
        let idx = (i * n + j) * n + k;
        if done[idx] { return memo[idx]; }
        let i0 = i;
        let mut m = i;
        // 合并 A[i] 的连续段到 k
        while m + 1 <= j && a[m + 1] == a[i] { m += 1; }
        let ni = m;
        let nk = k + m - i0;
        let mut ans = Self::dp(ni + 1, j, 0, a, n, memo, done)
            + (nk as i32 + 1) * (nk as i32 + 1);
        let mut m2 = ni + 1;
        while m2 <= j {
            if a[ni] == a[m2] {
                let cand = Self::dp(ni + 1, m2 - 1, 0, a, n, memo, done)
                    + Self::dp(m2, j, nk + 1, a, n, memo, done);
                if cand > ans { ans = cand; }
            }
            m2 += 1;
        }
        done[idx] = true;
        memo[idx] = ans;
        ans
    }

    pub fn remove_boxes(boxes: Vec<i32>) -> i32 {
        let n = boxes.len();
        if n == 0 { return 0; }
        let size = n * n * n;
        let mut memo = vec![0i32; size];
        let mut done = vec![false; size];
        Self::dp(0, n - 1, 0, &boxes, n, &mut memo, &mut done)
    }
}
