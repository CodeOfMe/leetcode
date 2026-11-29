// 1031. Maximum Sum of Two Non-Overlapping Subarrays
impl Solution {
    // 固定长度为 L 的窗口做主循环，另一段（长度 M）用预处理的极值数组补齐：
    //   r[i] = 起点 >= i 的长度 M 窗口的最大和
    //   l[j] = 终点 <= j-1 的长度 M 窗口的最大和
    // 注意：预处理用的是 M（不是 L）。仓库里 python3/1031.py 被误改成 L，
    // 三个官方样例都过不了；这里移植的是正确版本（原始 commit 的写法）。
    pub fn max_sum_two_no_overlap(a: Vec<i32>, l_len: i32, m_len: i32) -> i32 {
        let n = a.len();
        let (l, m) = (l_len as usize, m_len as usize);
        let mut lbest = vec![0i32; n];
        let mut rbest = vec![0i32; n];

        // rbest[i]：所有起点 >= i 的长度 M 窗口和的最大值
        let mut sm = 0;
        for i in 0..m - 1 {
            sm += a[i];
        }
        for j in 0..=n - m {
            sm += a[j + m - 1];
            for i in 0..=j {
                if sm > rbest[i] {
                    rbest[i] = sm;
                }
            }
            sm -= a[j];
        }

        // lbest[j]：所有终点 <= j-1 的长度 M 窗口和的最大值
        sm = 0;
        for i in (n - m + 1..n).rev() {
            sm += a[i];
        }
        for i in (m - 1..n).rev() {
            sm += a[i - m + 1];
            for j in i + 1..n {
                if sm > lbest[j] {
                    lbest[j] = sm;
                }
            }
            sm -= a[i];
        }

        // 主循环：枚举长度 L 的窗口，左边或右边拼一个长度 M 的窗口
        sm = 0;
        for i in 0..l - 1 {
            sm += a[i];
        }
        let mut res = 0;
        for j in 0..=n - l {
            sm += a[j + l - 1];
            if j >= m {
                res = res.max(sm + lbest[j - 1]);
            }
            if j + l < n {
                res = res.max(sm + rbest[j + l]);
            }
            sm -= a[j];
        }
        res
    }
}
