// 598. Range Addition II
impl Solution {
    pub fn max_count(m: i32, n: i32, ops: Vec<Vec<i32>>) -> i32 {
        if ops.is_empty() {
            // 如果没有操作，返回整个矩阵的大小
            return m * n;
        }
        // 操作中的最小行数和最小列数
        let min_row = ops.iter().map(|op| op[0]).min().unwrap();
        let min_col = ops.iter().map(|op| op[1]).min().unwrap();
        // 最大可能的小矩形个数为：最小行数 * 最小列数
        min_row * min_col
    }
}
