// 118. Pascal's Triangle
impl Solution {
    // 生成杨辉三角的前 num_rows 行
    pub fn generate(num_rows: i32) -> Vec<Vec<i32>> {
        let n = num_rows as usize;
        let mut res: Vec<Vec<i32>> = Vec::new();
        if n == 0 {
            return res; // 非正返回空
        }
        res.push(vec![1]); // 首行 [1]
        for r in 1..n {
            let mut row = vec![1; r + 1]; // 首尾固定为 1
            // 中间元素为上一行相邻两元素之和
            for i in 1..r {
                row[i] = res[r - 1][i - 1] + res[r - 1][i];
            }
            res.push(row);
        }
        res
    }
}
