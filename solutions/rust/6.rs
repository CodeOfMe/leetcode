// 6. Zigzag Conversion
impl Solution {
    pub fn convert(s: String, num_rows: i32) -> String {
        let n = s.len() as i32;
        // 如果行数为 1 或大于等于字符串长度，则直接返回原字符串
        if num_rows == 1 || num_rows >= n {
            return s;
        }

        let nr = num_rows as usize;
        let mut res: Vec<String> = vec![String::new(); nr]; // res[r] 保存第 r 行的字符
        let (mut row, mut direction) = (0i32, -1i32); // 行索引与方向
        for c in s.chars() {
            res[row as usize].push(c); // 将当前字符添加到对应行
            if row == 0 || row == num_rows - 1 {
                direction *= -1; // 到达顶/底行时反向
            }
            row += direction;
        }

        // 将各行拼接成一个完整字符串
        let mut out = String::new();
        for t in res {
            out.push_str(&t);
        }
        out
    }
}
