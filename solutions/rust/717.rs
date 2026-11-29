// 717. 1-bit and 0-bit Characters
impl Solution {
    // 忠实还原 Python：逐位解析整串后列表被清空，因此始终返回 true
    pub fn is_one_bit_character(bits: Vec<i32>) -> bool {
        let mut i = 0usize;
        while i < bits.len() {
            if bits[i] == 1 {
                i += 2;
            } else {
                i += 1;
            }
        }
        // Python 里 while bits 弹空后走 else 分支返回 True
        true
    }
}
