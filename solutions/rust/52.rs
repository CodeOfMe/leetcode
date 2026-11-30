// 52. N-Queens II
impl Solution {
    // i 当前行索引，l/r 左右斜线掩码，m 列占用状态
    fn dfs(n: usize, i: usize, l: &mut Vec<usize>, r: &mut Vec<usize>, m: &mut Vec<usize>, res: &mut i32) {
        if i == n {
            *res += 1;
            return;
        }
        // 更新左斜线掩码状态：整体左移并补 0
        for j in 0..n - 1 {
            l[j] = l[j + 1];
        }
        l[n - 1] = 0;
        // 更新右斜线掩码状态：整体右移并补 0
        for j in (1..n).rev() {
            r[j] = r[j - 1];
        }
        r[0] = 0;

        for j in 0..n {
            if m[j] == 0 && l[j] == 0 && r[j] == 0 {
                m[j] = 1;
                l[j] = 1;
                r[j] = 1;
                Self::dfs(n, i + 1, l, r, m, res);
                m[j] = 0;
                l[j] = 0;
                r[j] = 0;
            }
        }
    }

    pub fn total_n_queens(n: i32) -> i32 {
        // dfs 计算 n×n 棋盘上互不冲突的皇后放置方法总数
        let nn = n as usize;
        let mut res: i32 = 0;
        let mut l = vec![0usize; nn];
        let mut r = vec![0usize; nn];
        let mut m = vec![0usize; nn];
        Self::dfs(nn, 0, &mut l, &mut r, &mut m, &mut res);
        res
    }
}
