// 547. Number of Provinces
impl Solution {
    // 忠实移植 Python：用矩阵对角线 m[i][i] 当"是否已访问"标记，深度优先探索朋友圈。
    fn explore(i: usize, m: &mut Vec<Vec<i32>>, n: usize) {
        m[i][i] = 0;
        for j in 0..n {
            if i != j && m[i][j] == m[j][j] && m[j][j] == 1 {
                Self::explore(j, m, n);
            }
        }
    }

    pub fn find_circle_num(mut is_connected: Vec<Vec<i32>>) -> i32 {
        let n = is_connected.len();
        let mut res = 0;
        for i in 0..n {
            if is_connected[i][i] == 1 {
                Self::explore(i, &mut is_connected, n);
                res += 1;
            }
        }
        res
    }
}
