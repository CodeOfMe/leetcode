// 59. Spiral Matrix II
impl Solution {
    pub fn generate_matrix(n: i32) -> Vec<Vec<i32>> {
        // 按螺旋方向填充，遇到边界或已填格子就右转
        let n = n as usize;
        let mut matrix = vec![vec![0i32; n]; n];
        let mut num = 1i32;
        let (mut i, mut j) = (0usize, 0usize);
        let mut dir = b'r';
        loop {
            if i >= n || j >= n || matrix[i][j] != 0 {
                break;
            }
            matrix[i][j] = num;
            num += 1;
            match dir {
                b'r' => {
                    if j + 1 < n && matrix[i][j + 1] == 0 {
                        j += 1;
                    } else {
                        i += 1;
                        dir = b'd';
                    }
                }
                b'd' => {
                    if i + 1 < n && matrix[i + 1][j] == 0 {
                        i += 1;
                    } else {
                        j -= 1;
                        dir = b'l';
                    }
                }
                b'l' => {
                    if j > 0 && matrix[i][j - 1] == 0 {
                        j -= 1;
                    } else {
                        i -= 1;
                        dir = b'u';
                    }
                }
                _ => {
                    if i > 0 && matrix[i - 1][j] == 0 {
                        i -= 1;
                    } else {
                        j += 1;
                        dir = b'r';
                    }
                }
            }
        }
        matrix
    }
}
