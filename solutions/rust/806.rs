// 806. Number of Lines To Write String
impl Solution {
    pub fn number_of_lines(widths: Vec<i32>, s: String) -> Vec<i32> {
        // 逐字累加宽度写满一行(100)就换行，返回 [行数, 最后一行已用宽度]。
        let mut left = 0i32; // 当前行已使用的宽度
        let mut lines = 1i32;
        for ch in s.chars() {
            let w = widths[(ch as u8 - b'a') as usize];
            if left + w <= 100 {
                left += w;
            } else {
                lines += 1;
                left = w;
            }
        }
        vec![lines, left]
    }
}
