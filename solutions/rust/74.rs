// 74. Search a 2D Matrix
impl Solution {
    pub fn search_matrix(matrix: Vec<Vec<i32>>, target: i32) -> bool {
        // 把矩阵拉直成一维有序数组做二分
        let m = matrix.len();
        if m == 0 {
            return false;
        }
        let n = matrix[0].len();
        let mut lo: usize = 0;
        let mut hi: usize = m * n;
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            let v = matrix[mid / n][mid % n];
            if v == target {
                return true;
            } else if v < target {
                lo = mid + 1;
            } else {
                if mid == 0 {
                    return false;
                }
                hi = mid - 1;
            }
        }
        false
    }
}
