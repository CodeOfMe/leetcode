// 119. Pascal's Triangle II
impl Solution {
    // 返回杨辉三角的第 row_index 行（滚动一维数组迭代）
    pub fn get_row(row_index: i32) -> Vec<i32> {
        let n = (row_index + 1) as usize;
        let mut row = vec![0i32; n];
        row[0] = 1; // 初始行 [1]
        // 自上一层滚动生成到第 row_index 层
        for r in 1..n {
            row[r] = 1; // 新行末元素为 1
            // 从右往左更新，避免覆盖
            for i in (1..r).rev() {
                row[i] = row[i - 1] + row[i];
            }
            row[0] = 1;
        }
        row
    }
}
