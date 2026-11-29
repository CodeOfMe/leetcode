// 1253. Reconstruct a 2-Row Binary Matrix
impl Solution {
    // 贪心：列和 2 两行都填 1；列和 1 优先填剩余容量较大的一行；容量不足或最终未归零返回空
    pub fn reconstruct_matrix(mut upper: i32, mut lower: i32, colsum: Vec<i32>) -> Vec<Vec<i32>> {
        let n = colsum.len();
        let mut res = vec![vec![0i32; n], vec![0i32; n]];
        for j in 0..n {
            let sm = colsum[j];
            if sm == 2 {
                if upper == 0 || lower == 0 {
                    return vec![];
                }
                upper -= 1;
                lower -= 1;
                res[0][j] = 1;
                res[1][j] = 1;
            } else if sm != 0 {
                if upper == 0 && lower == 0 {
                    return vec![];
                }
                if upper >= lower {
                    upper -= 1;
                    res[0][j] = 1;
                } else {
                    lower -= 1;
                    res[1][j] = 1;
                }
            }
        }
        if upper != 0 || lower != 0 {
            return vec![];
        }
        res
    }
}
