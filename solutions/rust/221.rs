// 221. Maximal Square
impl Solution {
    // 忠实移植 Python：原算法把字符单元原地转成整数并复用，这里用 i32 工作网格模拟。
    pub fn maximal_square(matrix: Vec<Vec<char>>) -> i32 {
        let rows = matrix.len();
        if rows == 0 {
            return 0;
        }
        let cols = matrix[0].len();
        let mut g = vec![vec![0i32; cols]; rows];
        for i in 0..rows {
            for j in 0..cols {
                g[i][j] = matrix[i][j] as i32 - '0' as i32;
            }
        }

        let mut res = 0;
        let mut count = 0;
        for i in 0..rows {
            for j in 0..cols {
                if g[i][j] != 0 {
                    count = 1;
                    if j > 0 && g[i][j - 1] != 0 {
                        g[i][j] += g[i][j - 1];
                    }
                    if i >= 1 && g[i - 1][j] != 0 {
                        let mut k = i as i32 - 1;
                        let mut currmin = i32::MAX; // 模拟 curr 列表的 min
                        while k >= 0
                            && k >= i as i32 - g[i][j] + 1
                            && g[k as usize][j] != 0
                        {
                            if g[k as usize][j] >= count + 1 {
                                currmin = std::cmp::min(currmin, g[k as usize][j]);
                                if currmin >= count + 1 {
                                    count += 1;
                                }
                            } else {
                                break;
                            }
                            k -= 1;
                        }
                    }
                    res = std::cmp::max(res, count * count);
                }
            }
        }
        res
    }
}
