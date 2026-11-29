// 498. Diagonal Traverse
impl Solution {
    pub fn find_diagonal_order(mat: Vec<Vec<i32>>) -> Vec<i32> {
        // 双指针模拟对角线遍历，方向 d 控制转折。
        let n = mat.len();
        let m = if n > 0 { mat[0].len() } else { 0 };
        let mut res: Vec<i32> = Vec::new();
        let (mut i, mut j, mut d) = (0i32, 0i32, 1i32);
        while i < n as i32 && j < m as i32 {
            res.push(mat[i as usize][j as usize]);
            if (j + 1 < m as i32 && (i == 0 && d == 1)) || (i == n as i32 - 1 && d == -1) {
                j += 1;
                d = -d;
            } else if (i + 1 < n as i32 && (j == 0 && d == -1)) || (j == m as i32 - 1 && d == 1) {
                i += 1;
                d = -d;
            } else if d == 1 {
                i -= 1;
                j += 1;
            } else {
                i += 1;
                j -= 1;
            }
        }
        res
    }
}
