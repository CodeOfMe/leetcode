// 85. Maximal Rectangle
// 在 int 副本里把每个 1 位置改写为向左连续 1 的个数，再向上枚举求最大全 1 矩形
impl Solution {
    pub fn maximal_rectangle(matrix: Vec<Vec<char>>) -> i32 {
        let m = matrix.len();
        if m == 0 {
            return 0;
        }
        let n = matrix[0].len();
        if n == 0 {
            return 0;
        }

        // 转成 int 工作数组，语义等价于 Python 里把字符改写为整数
        let mut a = vec![vec![0i32; n]; m];
        for i in 0..m {
            for j in 0..n {
                a[i][j] = matrix[i][j] as i32 - '0' as i32;
            }
        }

        let mut res = 0;
        for i in 0..m {
            for j in 0..n {
                if a[i][j] != 0 {
                    // 当前位置不是 0，更新为左边连续 1 的数量
                    if j > 0 && a[i][j - 1] != 0 {
                        a[i][j] = a[i][j - 1] + 1;
                    } else {
                        a[i][j] = 1;
                    }

                    // 向上枚举，记录最小宽度和累计面积
                    let mut mn = a[i][j];
                    let mut sm = 0;
                    let mut k = i + 1;
                    while k > 0 && a[k - 1][j] != 0 {
                        if a[k - 1][j] < mn {
                            sm = (i - k + 2) as i32 * a[k - 1][j];
                            mn = a[k - 1][j];
                        } else {
                            sm += mn;
                        }
                        res = res.max(sm);
                        k -= 1;
                    }
                }
            }
        }
        res
    }
}
